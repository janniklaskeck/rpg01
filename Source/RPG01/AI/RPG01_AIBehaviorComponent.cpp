// Copyright (c), 2026, Jan-Niklas Keck

#include "RPG01_AIBehaviorComponent.h"

#include "AI/RPG01_AIController.h"
#include "Behaviors/RPG01_AIBehavior_Base.h"
#include "Character/RPG01_Character_Base.h"
#include "Util/RPG01_GameplayStatics.h"
#include "NavigationSystem.h"
#include "Behaviors/RPG01_AIBehavior_ProfileDataAsset.h"

URPG01_AIBehaviorComponent::URPG01_AIBehaviorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	SetAutoActivate(false); // Deactivate by default, activate when this belongs to an NPC

	OnComponentActivated.AddDynamic(this, &URPG01_AIBehaviorComponent::OnActivated);
	OnComponentDeactivated.AddDynamic(this, &URPG01_AIBehaviorComponent::OnDeactivated);
}

void URPG01_AIBehaviorComponent::BeginPlay()
{
	Super::BeginPlay();

	AIController = GetOwner<ARPG01_AIController>();
	check(AIController);

	ControlledCharacter = AIController->GetPawn<ARPG01_Character_Base>();
	if (ControlledCharacter && !ControlledCharacter->IsPlayerCharacter())
	{
		SetActive(true);
	}
	else
	{
		AIController->OnPossessedPawnChanged.AddDynamic(this, &URPG01_AIBehaviorComponent::OnPossessedPawnChanged);
	}
}

void URPG01_AIBehaviorComponent::OnActivated(UActorComponent* Component, bool bReset)
{
	BindToEvents();
}

void URPG01_AIBehaviorComponent::OnDeactivated(UActorComponent* Component)
{
	UnbindFromEvents();
}

void URPG01_AIBehaviorComponent::BindToEvents()
{
	if (!ControlledCharacter)
	{
		return;
	}

	ControlledCharacter->OnEncounterStartedEvent.AddDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterStarted);
	ControlledCharacter->OnEncounterEndedEvent.AddDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterEnded);

	ControlledCharacter->OnEncounterTurnStartedEvent.AddDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterTurnStarted);
	ControlledCharacter->OnEncounterTurnEndedEvent.AddDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterTurnEnded);
}

void URPG01_AIBehaviorComponent::UnbindFromEvents()
{
	if (!ControlledCharacter)
	{
		return;
	}

	ControlledCharacter->OnEncounterStartedEvent.RemoveDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterStarted);
	ControlledCharacter->OnEncounterEndedEvent.RemoveDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterEnded);

	ControlledCharacter->OnEncounterTurnStartedEvent.RemoveDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterTurnStarted);
	ControlledCharacter->OnEncounterTurnEndedEvent.RemoveDynamic(this, &URPG01_AIBehaviorComponent::OnEncounterTurnEnded);
}

TArray<ARPG01_Character_Base*> URPG01_AIBehaviorComponent::GetPotentialTargets() const
{
	TArray<ARPG01_Character_Base*> PotentialTargets;
	for (ARPG01_Character_Base* Character : AIController->GetPerceivedCharacters())
	{
		if (Character->IsAlive())
		{
			PotentialTargets.Add(Character);
		}
	}

	return PotentialTargets;
}

void URPG01_AIBehaviorComponent::SetAIBehaviorProfile(URPG01_AIBehavior_ProfileDataAsset* NewAIBehaviorProfile)
{
	AIBehaviorProfile = NewAIBehaviorProfile;

	if (!AIBehaviorProfile)
	{
		return;
	}

	for (URPG01_AIBehavior_Base* BehaviorInstance : AIBehaviorProfile->Behaviors)
	{
		if (ensure(IsValid(BehaviorInstance)))
		{
			BehaviorInstance->Init(this);
		}
	}
}

URPG01_AIBehavior_Base* URPG01_AIBehaviorComponent::SelectNextBehavior() const
{
	if (!ensure(AIBehaviorProfile))
	{
		return nullptr;
	}

	float HighestScore = -1.f;
	URPG01_AIBehavior_Base* NextBehavior = nullptr;
	for (URPG01_AIBehavior_Base* Behavior : AIBehaviorProfile->Behaviors)
	{
		if (!ensure(IsValid(Behavior)))
		{
			continue;
		}

		const float Score = Behavior->CalculateScore();
		UE_VLOG(AIController, LogTemp, Warning, TEXT("URPG01_AIBehaviorComponent::SelectNextBehavior: '%s' => %f"), *Behavior->GetName(), Score);
		if (Score >= 0 && Score > HighestScore)
		{
			HighestScore = Score;
			NextBehavior = Behavior;
		}
	}

	return NextBehavior;
}

void URPG01_AIBehaviorComponent::ExecuteNextBehavior()
{
	ensure(AIBehaviorProfile);

	URPG01_AIBehavior_Base* NextBehavior = SelectNextBehavior();
	if (!NextBehavior)
	{
		UE_VLOG(this, LogTemp, Warning, TEXT("Behavior Execution Finished"));
		return;
	}

	UE_VLOG(this, LogTemp, Warning, TEXT("Executing Behavior: %s"), *NextBehavior->GetName());
	NextBehavior->Execute();
}

void URPG01_AIBehaviorComponent::OnBehaviorFinishedExecution(URPG01_AIBehavior_Base* Behavior)
{
	if (bTurnActive)
	{
		ExecuteNextBehavior();
	}
}

void URPG01_AIBehaviorComponent::CancelActiveBehaviors()
{
	if (!AIBehaviorProfile)
	{
		return;
	}

	for (URPG01_AIBehavior_Base* Behavior : AIBehaviorProfile->Behaviors)
	{
		if (!ensure(IsValid(Behavior)))
		{
			continue;
		}

		Behavior->CancelBehavior();
	}
}

void URPG01_AIBehaviorComponent::OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	AIController->OnPossessedPawnChanged.RemoveDynamic(this, &URPG01_AIBehaviorComponent::OnPossessedPawnChanged);

	ControlledCharacter = Cast<ARPG01_Character_Base>(NewPawn);
	if (ensure(ControlledCharacter) && !ControlledCharacter->IsPlayerCharacter())
	{
		SetActive(true);
	}
}

void URPG01_AIBehaviorComponent::OnEncounterStarted()
{
}

void URPG01_AIBehaviorComponent::OnEncounterEnded()
{
	CancelActiveBehaviors();
}

void URPG01_AIBehaviorComponent::OnEncounterTurnStarted()
{
	bTurnActive = true;

	UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this);
	if (ensure(NavSystem) && UNavigationSystemV1::IsNavigationBeingBuiltOrLocked(this))
	{
		NavSystem->OnNavigationGenerationFinishedDelegate.AddDynamic(this, &URPG01_AIBehaviorComponent::OnNavSystemRebuildFinished);
	}
	else
	{
		ExecuteNextBehavior();
	}
}

void URPG01_AIBehaviorComponent::OnEncounterTurnEnded()
{
	bTurnActive = false;
}

void URPG01_AIBehaviorComponent::OnNavSystemRebuildFinished(ANavigationData* NavData)
{
	UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this);
	if (ensure(NavSystem))
	{
		NavSystem->OnNavigationGenerationFinishedDelegate.RemoveDynamic(this, &URPG01_AIBehaviorComponent::OnNavSystemRebuildFinished);
	}

	ExecuteNextBehavior();
}
