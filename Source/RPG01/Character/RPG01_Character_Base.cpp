// Copyright (c), 2026, Jan-Niklas Keck


#include "Character/RPG01_Character_Base.h"

#include "Ability/RPG01_AbilitySystemComponent.h"
#include "Ability/RPG01_CharacterActionDataAsset.h"
#include "Ability/RPG01_GameplayAbility_Base.h"
#include "Ability/RPG01_GameplayAbility_CharacterAction.h"
#include "Character/RPG01_CharacterActionComponent.h"
#include "Character/RPG01_CharacterAttributeSet.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Core/RPG01_CharacterManagerComponent.h"
#include "Interaction/RPG01_InteractableComponent.h"
#include "Inventory/RPG01_InventoryComponent_Character.h"
#include "Tags/RPG01_GameplayTags.h"
#include "UI/RPG01_Widget3D_Character.h"
#include "Util/RPG01_GameplayStatics.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/DecalComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Navigation/PathFollowingComponent.h"
#include "NavAreas/NavArea_Default.h"
#include "NavAreas/NavArea_Null.h"
#include "NavModifierComponent.h"
#include "AI/RPG01_AIController.h"
#include "RPG01_CharacterFormationComponent.h"

ARPG01_Character_Base::ARPG01_Character_Base()
{
	PrimaryActorTick.bCanEverTick = true;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	InteractionRange = CreateDefaultSubobject<USphereComponent>(TEXT("Interaction Range"));
	InteractionRange->SetupAttachment(RootComponent);

	InteractionRange->SetSphereRadius(100.0f);
	InteractionRange->SetCollisionProfileName(FName("OverlapAllDynamic"));

	UCharacterMovementComponent* MovementComponent = GetCharacterMovement();

	MovementComponent->GravityScale = 1.5f;
	MovementComponent->MaxAcceleration = 1000.0f;
	MovementComponent->BrakingFrictionFactor = 1.0f;
	MovementComponent->BrakingDecelerationWalking = 1000.0f;
	MovementComponent->PerchRadiusThreshold = 20.0f;
	MovementComponent->bUseFlatBaseForFloorChecks = true;
	MovementComponent->RotationRate = FRotator(0.0f, 640.0f, 0.0f);
	MovementComponent->bOrientRotationToMovement = true;
	MovementComponent->AvoidanceConsiderationRadius = 150.0f;
	MovementComponent->AvoidanceWeight = 1.0f;
	MovementComponent->bConstrainToPlane = true;
	MovementComponent->bSnapToPlaneAtStart = true;
	MovementComponent->SetFixedBrakingDistance(200.0f);
	MovementComponent->SetFixedBrakingDistance(true);

	InteractableComponent = CreateDefaultSubobject<URPG01_InteractableComponent>("InteractableComponent");

	ASC = CreateDefaultSubobject<URPG01_AbilitySystemComponent>("ASC");
	ASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	ASC->SetIsReplicated(true);

	CharacterAttributeSet = CreateDefaultSubobject<URPG01_CharacterAttributeSet>("CharacterAttributeSet");

	CharacterSheetComponent = CreateDefaultSubobject<URPG01_CharacterSheetComponent>("CharacterSheetComponent");
	CharacterInventoryComponent = CreateDefaultSubobject<URPG01_InventoryComponent_Character>("CharacterInventoryComponent");

	ActionComponent = CreateDefaultSubobject<URPG01_CharacterActionComponent>("ActionComponent");

	SelectionDecalComponent = CreateDefaultSubobject<UDecalComponent>("SelectionDecalComponent");
	SelectionDecalComponent->SetupAttachment(RootComponent);

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>("WidgetComponent");
	WidgetComponent->SetupAttachment(RootComponent);

	NavModifierComponent = CreateDefaultSubobject<UNavModifierComponent>("NavModifierComponent");

	FormationComponent = CreateDefaultSubobject<URPG01_CharacterFormationComponent>("FormationComponent");
}

void ARPG01_Character_Base::BeginPlay()
{
	Super::BeginPlay();

	TeamId = FGenericTeamId((uint8)StartingFaction);

	InteractableComponent->SetHighlightMeshComponent(GetMesh());

	SelectionDecalComponent->CreateDynamicMaterialInstance();

	URPG01_Widget3D_Character* Widget = GetCharacterWidget();
	if (Widget)
	{
		Widget->Init(this);
	}

	URPG01_CharacterManagerComponent* CharacterManagerComponet = URPG01_GameplayStatics::GetCharacterManagerComponent(this);
	if (CharacterManagerComponet)
	{
		CharacterManagerComponet->RegisterCharacter(this);
	}

	ASC->OnAbilityEnded.AddUObject(this, &ARPG01_Character_Base::OnAbilityEnded);

	ASC->GenericGameplayEventCallbacks.FindOrAdd(RPG01::EVENT::Encounter_Start).AddUObject(this, &ARPG01_Character_Base::OnEncounterStarted);
	ASC->GenericGameplayEventCallbacks.FindOrAdd(RPG01::EVENT::Encounter_End).AddUObject(this, &ARPG01_Character_Base::OnEncounterEnded);
	ASC->GenericGameplayEventCallbacks.FindOrAdd(RPG01::EVENT::Encounter_Turn_Start).AddUObject(this, &ARPG01_Character_Base::OnEncounterTurnStarted);
	ASC->GenericGameplayEventCallbacks.FindOrAdd(RPG01::EVENT::Encounter_Turn_End).AddUObject(this, &ARPG01_Character_Base::OnEncounterTurnEnded);

	ASC->GetGameplayAttributeValueChangeDelegate(URPG01_CharacterAttributeSet::GetHPAttribute()).AddUObject(this, &ARPG01_Character_Base::OnHPChanged);

	for (TSubclassOf<URPG01_GameplayAbility_Base> DefaultAbilityClass : DefaultAbilities)
	{
		if (DefaultAbilityClass)
		{
			FGameplayAbilitySpec Spec(DefaultAbilityClass);
			ASC->GiveAbility(Spec);
		}
	}
}

void ARPG01_Character_Base::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	AIController = Cast<ARPG01_AIController>(NewController);

	ASC->InitAbilityActorInfo(this, this);
	SetOwner(NewController);

	if (AIController)
	{
		AIController->SetBehaviorProfile(AIBehaviorProfile);
	}
}

bool ARPG01_Character_Base::ActivateCharacterActionAbility(URPG01_CharacterActionDataAsset* ActionData)
{
	if (!ActionData || !ActionData->GrantedAbility)
	{
		return false;
	}

	TSubclassOf<URPG01_GameplayAbility_CharacterAction> AbilityClassToActivate = ActionData->GrantedAbility;

	const bool bActivationSuccess = ASC->TryActivateAbilityByClass(AbilityClassToActivate);
	if (bActivationSuccess)
	{
		ActiveActionAbilityHandle = ASC->FindAbilitySpecFromClass(AbilityClassToActivate)->Handle;
	}

	return bActivationSuccess;
}

bool ARPG01_Character_Base::CancelActiveActionAbility()
{
	if (ActiveActionAbilityHandle.IsValid())
	{
		ASC->CancelAbilityHandle(ActiveActionAbilityHandle);
		ActiveActionAbilityHandle = FGameplayAbilitySpecHandle();

		return true;
	}

	return false;
}

void ARPG01_Character_Base::OnAbilityEnded(const FAbilityEndedData& Data)
{
	if (ActiveActionAbilityHandle.IsValid() && ActiveActionAbilityHandle == Data.AbilitySpecHandle)
	{
		ActiveActionAbilityHandle = FGameplayAbilitySpecHandle();
	}
}

UAbilitySystemComponent* ARPG01_Character_Base::GetAbilitySystemComponent() const
{
	return ASC;
}

URPG01_AbilitySystemComponent* ARPG01_Character_Base::GetRPGAbilitySystemComponent() const
{
	return ASC;
}

void ARPG01_Character_Base::SetGenericTeamId(const FGenericTeamId& TeamID)
{
	this->TeamId = TeamID;
}

FGenericTeamId ARPG01_Character_Base::GetGenericTeamId() const
{
	return TeamId;
}

ERPG01_Faction ARPG01_Character_Base::GetFaction() const
{
	return StartingFaction;
}

int32 ARPG01_Character_Base::GetGroupID() const
{
	return GroupID;
}

bool ARPG01_Character_Base::IsPlayerCharacter() const
{
	return GetFaction() == ERPG01_Faction::PlayerGroup;
}

void ARPG01_Character_Base::SetActorHighlighted(const bool bEnableHighlight)
{
	InteractableComponent->SetHighlightEnabled(bEnableHighlight);
}

bool ARPG01_Character_Base::IsActorHighlighted() const
{
	return InteractableComponent->IsActorHighlighted();
}

void ARPG01_Character_Base::SetActorSelected(const bool bEnableSelection)
{
	InteractableComponent->SetSelectionEnabled(bEnableSelection);

	if (IsPlayerCharacter())
	{
		//NavModifierComponent->SetAreaClass(bEnableSelection ? UNavArea_Default::StaticClass() : UNavArea_Null::StaticClass());

		FormationComponent->SetFormationLeader(bEnableSelection ? FormationComponent : nullptr, -1);

		if (bEnableSelection)
		{
			URPG01_CharacterManagerComponent* CharacterManagerComponent = URPG01_GameplayStatics::GetCharacterManagerComponent(this);
			int32 Index = 0;
			for (ARPG01_Character_Base* Character : CharacterManagerComponent->GetPlayerPartyCharacters())
			{
				if (Character == this)
				{
					continue;
				}

				Character->GetFormationComponent()->SetFormationLeader(FormationComponent, Index++);
			}
		}
	}
}

bool ARPG01_Character_Base::IsActorSelected() const
{
	return InteractableComponent->IsActorSelected();
}

URPG01_CharacterFormationComponent* ARPG01_Character_Base::GetFormationComponent() const
{
	return FormationComponent;
}

bool ARPG01_Character_Base::IsAlive() const
{
	return ASC->IsAlive();
}

void ARPG01_Character_Base::OnHPChanged(const FOnAttributeChangeData& ChangeData)
{
	if (FMath::IsNearlyZero(ChangeData.NewValue))
	{
		OnDeath();
	}
	else if (ChangeData.NewValue > 0 && FMath::IsNearlyZero(ChangeData.OldValue))
	{
		OnRevived();
	}
	else if (ChangeData.NewValue < ChangeData.OldValue)
	{
		FGameplayEventData Payload;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, RPG01::EVENT::HitReaction, Payload);
	}
}

void ARPG01_Character_Base::OnDeath()
{
	// Send both events to activate relevant abilities, they will check whether it's on a player character or not
	// Player characters usually fall unconscious and start the dying process first, NPCs usually die immediately
	FGameplayEventData Payload;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, RPG01::EVENT::Dying, Payload);
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, RPG01::EVENT::Death, Payload);
}

void ARPG01_Character_Base::OnRevived()
{
	// Should only happen to player characters when recovering from dying
	ensure(IsPlayerCharacter());

	FGameplayEventData Payload;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, RPG01::EVENT::Revive, Payload);
}

URPG01_CharacterSheetComponent* ARPG01_Character_Base::GetCharacterSheetComponent() const
{
	return CharacterSheetComponent;
}

URPG01_InventoryComponent_Character* ARPG01_Character_Base::GetCharacterInventoryComponent() const
{
	return CharacterInventoryComponent;
}

URPG01_CharacterActionComponent* ARPG01_Character_Base::GetActionBarComponent() const
{
	return ActionComponent;
}

UDecalComponent* ARPG01_Character_Base::GetSelectionDecalComponent() const
{
	return SelectionDecalComponent;
}

URPG01_Widget3D_Character* ARPG01_Character_Base::GetCharacterWidget() const
{
	return Cast<URPG01_Widget3D_Character>(WidgetComponent->GetUserWidgetObject());
}

#pragma region EncounterEvents
bool ARPG01_Character_Base::IsInEncounter() const
{
	return bIsInEncounter;
}

void ARPG01_Character_Base::OnEncounterStarted(const FGameplayEventData* EventData)
{
	bIsInEncounter = true;

	NavModifierComponent->SetAreaClass(UNavArea_Null::StaticClass());

	OnEncounterStartedEvent.Broadcast();
}

void ARPG01_Character_Base::OnEncounterEnded(const FGameplayEventData* EventData)
{
	bIsInEncounter = false;

	OnEncounterEndedEvent.Broadcast();
}

void ARPG01_Character_Base::OnEncounterTurnStarted(const FGameplayEventData* EventData)
{
	if (IsAlive() && ensure(TurnStartEffect))
	{
		ASC->ApplyGameplayEffectToSelf(TurnStartEffect.GetDefaultObject(), 1.f, ASC->MakeEffectContext());
	}

	URPG01_GameplayStatics::FocusCameraOnCharacter(this);
	if (IsPlayerCharacter())
	{
		URPG01_GameplayStatics::SelectPlayerCharacter(this, this);
	}

	NavModifierComponent->SetAreaClass(UNavArea_Default::StaticClass());

	OnEncounterTurnStartedEvent.Broadcast();
}

void ARPG01_Character_Base::OnEncounterTurnEnded(const FGameplayEventData* EventData)
{
	NavModifierComponent->SetAreaClass(UNavArea_Null::StaticClass());

	OnEncounterTurnEndedEvent.Broadcast();
}

void ARPG01_Character_Base::OnEncounterCharacterAdded(const FGameplayEventData* EventData)
{
	GetMovementComponent()->StopMovementImmediately();
}

void ARPG01_Character_Base::OnEncounterCharacterRemoved(const FGameplayEventData* EventData)
{

}

#pragma endregion EncounterEvents
