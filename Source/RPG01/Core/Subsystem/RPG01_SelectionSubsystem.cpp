// Copyright (c) 2026, Jan-Niklas Keck


#include "Core/Subsystem/RPG01_SelectionSubsystem.h"

#include "Character/RPG01_Character_Base.h"
#include "Interaction/RPG01_SelectionInterface.h"
#include "Player/RPG01_PlayerController.h"
#include "RPG01/RPG01.h"
#include "RPG01_SubsystemSettings.h"
#include "Ability/Util/RPG01_PathPreviewActor.h"
#include "Character/RPG01_CharacterSheetComponent.h"

#include "Engine/DecalActor.h"
#include "GenericTeamAgentInterface.h"
#include "Components/DecalComponent.h"

void URPG01_SelectionSubsystem::PlayerControllerChanged(APlayerController* NewPlayerController)
{
	Super::PlayerControllerChanged(NewPlayerController);

	PlayerController = Cast<ARPG01_PlayerController>(NewPlayerController);

	SpawnRangeVisualizationActor();

	PathPreviewActor = GetWorld()->SpawnActor<ARPG01_PathPreviewActor>(GetDefault<URPG01_SubsystemSettings>()->PathPreviewClass);
}

void URPG01_SelectionSubsystem::Tick(float DeltaTime)
{
	const bool bHit = TraceSelection(SelectionHitResult);

	UpdateHighlightedActor();
}

TStatId URPG01_SelectionSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(URPG01_SelectionSubsystem, STATGROUP_Tickables);
}

void URPG01_SelectionSubsystem::SetSelectionState(const ERPG01_SelectionState NewState, const float SelectionRange, const bool bVisualizeRange, const bool bDoCheckAttitude, const ETeamAttitude::Type InTargetAttitude)
{
	CurrentSelectionState = NewState;
	CurrentSelectionRange = SelectionRange;

	bCheckAttitude = bDoCheckAttitude;
	TargetAttitude = InTargetAttitude;

	SetRangeVisualizationEnabled(CurrentSelectedPlayerCharacter, bVisualizeRange, SelectionRange);
}

void URPG01_SelectionSubsystem::ResetSelectionState()
{
	SetSelectionState(ERPG01_SelectionState::Default);
	OnSelectionCompleted.Clear();
}

bool URPG01_SelectionSubsystem::TrySelectTargetUnderCursor()
{
	if (!SelectionHitResult.IsValidBlockingHit())
	{
		return false;
	}

	ARPG01_Character_Base* Character = Cast<ARPG01_Character_Base>(SelectionHitResult.GetActor());

	if (SelectPlayerCharacter(Character))
	{
		return true;
	}

	const bool bInRange = SelectionHitResult.IsValidBlockingHit() && IsSelectionInRange();
	OnSelectionCompleted.Broadcast(SelectionHitResult, bInRange);
	
	// Reset to party select as default mode
	SetSelectionState(ERPG01_SelectionState::Default);

	return true;
}

FHitResult URPG01_SelectionSubsystem::GetSelectionHitResult()
{
	return HoverHitResult;
}

bool URPG01_SelectionSubsystem::TraceSelection(FHitResult& OutHitResult)
{
	if (!PlayerController)
	{
		return false;
	}

	const ECollisionChannel SelectionChannel = CurrentSelectionState == ERPG01_SelectionState::Location ? ECC_WorldStatic : ECC_RPG01_Selection;
	const ETraceTypeQuery SelectionTypeQuery = UEngineTypes::ConvertToTraceType(SelectionChannel);

	PlayerController->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), false, HoverHitResult);
	PlayerController->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_WorldStatic), false, HoverHitResult);

	const bool bHit = PlayerController->GetHitResultUnderCursorByChannel(SelectionTypeQuery, false, OutHitResult);
	if (!bHit)
	{
		return false;
	}

	const bool bSelectingLocation = CurrentSelectionState == ERPG01_SelectionState::Location;

	AActor* HitActor = OutHitResult.GetActor();
	if (!HitActor || (!bSelectingLocation && !HitActor->Implements<URPG01_SelectionInterface>()))
	{
		SelectionHitResult.Reset();
		return false;
	}

	switch (CurrentSelectionState)
	{
	case ERPG01_SelectionState::Default:
	{
		const FGenericTeamId& HitActorTeamId = FGenericTeamId::GetTeamIdentifier(HitActor);
		if (HitActorTeamId != (uint8) ERPG01_Faction::PlayerGroup)
		{
			return false;
		}

		return false;
	}
	case ERPG01_SelectionState::Character:
	{
		if (!bCheckAttitude)
		{
			return true;
		}

		if (FGenericTeamId::GetAttitude(CurrentSelectedPlayerCharacter, HitActor) == TargetAttitude)
		{
			return true;
		}

		SelectionHitResult.Reset();
		return false;
	}
	case ERPG01_SelectionState::Object:
	{
		if (!HitActor->IsA<ARPG01_Character_Base>())
		{
			return true;
		}

		return false;
	}
	case ERPG01_SelectionState::Location:
	{
		return bHit;
	}
	default:
		return false;
	}
}

bool URPG01_SelectionSubsystem::IsSelectionInRange() const
{
	if (CurrentSelectionRange < 0.f)
	{
		return true;
	}

	FVector TargetLocation;
	if (CurrentSelectionState == ERPG01_SelectionState::Location)
	{
		TargetLocation = SelectionHitResult.ImpactPoint;
	}
	else
	{
		TargetLocation = SelectionHitResult.GetActor()->GetActorLocation();
	}

	const float DistanceToTarget = FVector::Distance(CurrentSelectedPlayerCharacter->GetActorLocation(), TargetLocation);
	const bool bInRange = DistanceToTarget < CurrentSelectionRange;

	return bInRange;
}

void URPG01_SelectionSubsystem::SelectCharacter(ARPG01_Character_Base* Character)
{
	if (CurrentSelectedPlayerCharacter != Character)
	{
		const URPG01_SubsystemSettings* Settings = GetDefault<URPG01_SubsystemSettings>();

		if (IsValid(CurrentSelectedPlayerCharacter))
		{
			UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(CurrentSelectedPlayerCharacter->GetSelectionDecalComponent()->GetDecalMaterial());
			MID->SetVectorParameterValue("BaseColor", Settings->DeselectedColor);
			CurrentSelectedPlayerCharacter->SetActorSelected(false);
		}

		if (IsValid(Character))
		{
			UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Character->GetSelectionDecalComponent()->GetDecalMaterial());
			MID->SetVectorParameterValue("BaseColor", Settings->SelectedColor);

			if (PathPreviewActor)
			{
				PathPreviewActor->SetActorLocation(Character->GetActorLocation());
				PathPreviewActor->Init(Character, -1.f);
			}
			Character->SetActorSelected(true);
		}
		else
		{
			PathPreviewActor->Init(nullptr, -1.f);
		}

		ARPG01_Character_Base* CharacterCache = CurrentSelectedPlayerCharacter;
		CurrentSelectedPlayerCharacter = Character;
		OnSelectedCharacterChanged.Broadcast(Character, CharacterCache);
	}
}

bool URPG01_SelectionSubsystem::SelectPlayerCharacter(ARPG01_Character_Base* Character)
{
	if (!Character || !Character->IsPlayerCharacter() || CurrentSelectionState != ERPG01_SelectionState::Default)
	{
		return false;
	}

	SelectCharacter(Character);

	return true;
}

ARPG01_Character_Base* URPG01_SelectionSubsystem::GetSelectedPlayerCharacter() const
{
	return CurrentSelectedPlayerCharacter;
}

void URPG01_SelectionSubsystem::UpdateHighlightedActor()
{
	AActor* NewHighlightedActor = SelectionHitResult.GetActor();

	const bool bSameHighlight = CurrentHighlightedActor == NewHighlightedActor;
	if (!bSameHighlight)
	{
		if (IsValid(CurrentHighlightedActor))
		{
			IRPG01_SelectionInterface* SelectionInterface = Cast<IRPG01_SelectionInterface>(CurrentHighlightedActor);
			SelectionInterface->SetActorHighlighted(false);

			CurrentHighlightedActor = nullptr;
		}

		if (IsValid(NewHighlightedActor) && NewHighlightedActor->Implements<URPG01_SelectionInterface>())
		{
			IRPG01_SelectionInterface* SelectionInterface = Cast<IRPG01_SelectionInterface>(NewHighlightedActor);
			SelectionInterface->SetActorHighlighted(true);

			CurrentHighlightedActor = NewHighlightedActor;
		}
	}
}

AActor* URPG01_SelectionSubsystem::GetHighlightedActor() const
{
	return CurrentHighlightedActor;
}

void URPG01_SelectionSubsystem::SetRangeVisualizationEnabled(ARPG01_Character_Base* Character, const bool bEnabled, const float Distance)
{
	check(IsValid(RangeVisualizationActor));

	RangeVisualizationActor->SetActorHiddenInGame(!bEnabled);

	if (!bEnabled || Distance < 0.f)
	{
		return;
	}

	FTransform NewTransform = FTransform::Identity;
	NewTransform.SetLocation(Character->GetActorLocation() - FVector(0.f, 0.f, 90.f));
	NewTransform.SetRotation(RangeVisualizationActor->GetActorRotation().Quaternion());
	NewTransform.SetScale3D(FVector(Distance / 100.f));
	RangeVisualizationActor->SetActorTransform(NewTransform);
}

void URPG01_SelectionSubsystem::SpawnRangeVisualizationActor()
{
	if (RangeVisualizationActor)
	{
		return;
	}

	const URPG01_SubsystemSettings* Settings = GetDefault<URPG01_SubsystemSettings>();
	RangeVisualizationActor = GetWorld()->SpawnActor<ADecalActor>(Settings->RangeVisualizationActorClass, FTransform::Identity);
	RangeVisualizationActor->CreateDynamicMaterialInstance();
	RangeVisualizationActor->SetActorHiddenInGame(true);
}

void URPG01_SelectionSubsystem::SetRemainingValidPathLength(const float NewLength)
{
	PathPreviewActor->SetRemainingDistance(NewLength);
}

float URPG01_SelectionSubsystem::GetPathForDistance(const float MaxDistance, TArray<FVector>& OutPathPoints) const
{
	return PathPreviewActor->GetPathForDistance(MaxDistance, OutPathPoints);
}

FNavPathSharedPtr URPG01_SelectionSubsystem::GetNavPathSharedPtr() const
{
	return PathPreviewActor->GetNavPathSharedPtr();
}

const FAIMoveRequest& URPG01_SelectionSubsystem::GetMoveRequest() const
{
	return PathPreviewActor->GetMoveRequest();
}

