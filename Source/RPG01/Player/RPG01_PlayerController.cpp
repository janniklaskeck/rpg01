// Copyright (c), 2026, Jan-Niklas Keck

#include "RPG01_PlayerController.h"

#include "Ability/RPG01_CharacterActionDataAsset.h"
#include "Character/RPG01_Character_Base.h"
#include "Core/Subsystem/RPG01_SelectionSubsystem.h"
#include "Player/RPG01_PlayerPawn.h"
#include "Util/RPG01_GameplayStatics.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "Tags/RPG01_GameplayTags.h"
#include "../../../../Plugins/Runtime/GameplayAbilities/Source/GameplayAbilities/Public/AbilitySystemBlueprintLibrary.h"
#include "RPG01_PlayerCameraManager.h"

ARPG01_PlayerController::ARPG01_PlayerController()
{
	bShowMouseCursor = true;
}

void ARPG01_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(MouseMappingContext, 0);
		}

		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			EnhancedInputComponent->BindAction(MoveCameraAction, ETriggerEvent::Triggered, this, &ARPG01_PlayerController::MoveCamera);
			EnhancedInputComponent->BindAction(ZoomCameraAction, ETriggerEvent::Triggered, this, &ARPG01_PlayerController::ZoomCamera);
			EnhancedInputComponent->BindAction(RotateCameraAction, ETriggerEvent::Triggered, this, &ARPG01_PlayerController::RotateCamera);
			EnhancedInputComponent->BindAction(ResetCameraAction, ETriggerEvent::Triggered, this, &ARPG01_PlayerController::ResetCamera);

			EnhancedInputComponent->BindAction(ConfirmAction, ETriggerEvent::Started, this, &ARPG01_PlayerController::Input_Confirm_Pressed);
			EnhancedInputComponent->BindAction(ConfirmAction, ETriggerEvent::Completed, this, &ARPG01_PlayerController::Input_Confirm_Released);

			EnhancedInputComponent->BindAction(CancelAction, ETriggerEvent::Started, this, &ARPG01_PlayerController::Input_Cancel_Pressed);
			EnhancedInputComponent->BindAction(CancelAction, ETriggerEvent::Completed, this, &ARPG01_PlayerController::Input_Cancel_Released);
		}
	}
}

void ARPG01_PlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledPawn = Cast<ARPG01_PlayerPawn>(InPawn);
	check(ControlledPawn);

	DefaultZoom = CameraZoom = MinZoomLevel;
}

void ARPG01_PlayerController::AcknowledgePossession(APawn* NewPawn)
{
	Super::AcknowledgePossession(NewPawn);

	ARPG01_Character_Base* NewCharacter = Cast<ARPG01_Character_Base>(NewPawn);
	if (NewCharacter)
	{
		NewCharacter->GetAbilitySystemComponent()->InitAbilityActorInfo(NewCharacter, NewCharacter);
	}
}

bool ARPG01_PlayerController::SetPause(bool bPause, FCanUnpause CanUnpauseDelegate)
{
	if (!Super::SetPause(bPause, CanUnpauseDelegate))
	{
		return false;
	}

	OnGamePaused.Broadcast(bPause);
	return true;
}

float ARPG01_PlayerController::GetCameraHeight() const
{
	return CameraZoom;
}

float ARPG01_PlayerController::GetCameraYaw() const
{
	return GetControlRotation().Yaw;
}

bool ARPG01_PlayerController::ActivateSelectedCharacterCharacterAction(URPG01_CharacterActionDataAsset* ActionData)
{
	ARPG01_Character_Base* ActiveCharacter = URPG01_GameplayStatics::GetSelectionSubsystem(this)->GetSelectedPlayerCharacter();
	if (!ActiveCharacter)
	{
		return false;
	}

	return ActiveCharacter->ActivateCharacterActionAbility(ActionData);
}

void ARPG01_PlayerController::MoveCamera(const FInputActionValue& Value)
{
	const FVector2D InputVector = Value.Get<FVector2D>();

	const FRotator ControlRot = GetControlRotation();
	
	const FVector ControlForwardVector = ControlRot.Vector();
	const FVector ControlRightVector = FRotationMatrix(ControlRot).GetScaledAxis(EAxis::Y);

	ControlledPawn->AddMovementInput(ControlForwardVector, InputVector.X);
	ControlledPawn->AddMovementInput(ControlRightVector, InputVector.Y);

	ARPG01_PlayerCameraManager* PCM = Cast<ARPG01_PlayerCameraManager>(PlayerCameraManager);
	PCM->CameraFollowCharacter(nullptr);
}

void ARPG01_PlayerController::ZoomCamera(const FInputActionValue& Value)
{
	const float ZoomDelta = Value.Get<float>() * ZoomScaling * GetWorld()->GetDeltaSeconds();
	const float ZoomLevel = CameraZoom - ZoomDelta;

	CameraZoom = FMath::Clamp(ZoomLevel, MinZoomLevel, MaxZoomLevel);
}

void ARPG01_PlayerController::RotateCamera(const FInputActionValue& Value)
{
	AddYawInput(Value.Get<float>() * RotationSpeed * GetWorld()->GetDeltaSeconds());
}

void ARPG01_PlayerController::ResetCamera(const FInputActionValue& Value)
{
	CameraZoom = DefaultZoom;
	
	SetControlRotation(FRotator::ZeroRotator);
}

void ARPG01_PlayerController::Input_Confirm_Pressed(const FInputActionValue& Value)
{
	
}

void ARPG01_PlayerController::Input_Confirm_Released(const FInputActionValue& Value)
{
	URPG01_SelectionSubsystem* SelectionSubsystem = GetLocalPlayer()->GetSubsystem<URPG01_SelectionSubsystem>();
	SelectionSubsystem->TrySelectTargetUnderCursor();
}

void ARPG01_PlayerController::Input_Cancel_Pressed(const FInputActionValue& Value)
{

}

void ARPG01_PlayerController::Input_Cancel_Released(const FInputActionValue& Value)
{
	URPG01_SelectionSubsystem* SelectionSubsystem = URPG01_GameplayStatics::GetSelectionSubsystem(this);
	ARPG01_Character_Base* SelectedCharacter = SelectionSubsystem->GetSelectedPlayerCharacter();
	if (!SelectedCharacter)
	{
		return;
	}
	
	UAbilitySystemComponent* ASC = SelectedCharacter->GetAbilitySystemComponent();

	FGameplayTagContainer TagsToCancel;
	TagsToCancel.AddTagFast(RPG01::ABILITY::Action);
	ASC->CancelAbilities(&TagsToCancel);

	FGameplayEventData Payload;
	Payload.TargetData.Add(new FGameplayAbilityTargetData_SingleTargetHit(SelectionSubsystem->GetSelectionHitResult()));
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(SelectedCharacter, RPG01::EVENT::Ability_ActionSelector, Payload);
}
