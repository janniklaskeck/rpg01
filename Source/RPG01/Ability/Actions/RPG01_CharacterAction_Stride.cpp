// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/Actions/RPG01_CharacterAction_Stride.h"

#include "Ability/RPG01_AbilitySystemComponent.h"
#include "Ability/Util/RPG01_PathPreviewActor.h"
#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterAttributeSet.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Core/RPG01_EncounterComponent.h"
#include "Core/Subsystem/RPG01_SelectionSubsystem.h"
#include "Util/RPG01_GameplayStatics.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_NavigationStatics.h"
#include "Core/RPG01_CharacterManagerComponent.h"

URPG01_CharacterAction_Stride::URPG01_CharacterAction_Stride()
{
	bResetRemainingMovementOnCommit = false;
}

bool URPG01_CharacterAction_Stride::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayTagContainer* SourceTags, 
	const FGameplayTagContainer* TargetTags, 
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

bool URPG01_CharacterAction_Stride::ShouldAbilityRespondToEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* Payload) const
{
	if (!Super::ShouldAbilityRespondToEvent(ActorInfo, Payload))
	{
		return false;
	}

	if (!Payload)
	{
		return false;
	}

	if (Payload->TargetData.Num() == 0)
	{
		return false;
	}

	return true;
}

void URPG01_CharacterAction_Stride::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!ensure(TriggerEventData))
	{
		K2_CancelAbility();
		return;
	}

	EventPayloadData = *TriggerEventData;
	EventHitResult = *EventPayloadData.TargetData.Get(0)->GetHitResult();

	if (!EventHitResult.IsValidBlockingHit())
	{
		K2_CancelAbility();
		return;
	}

	bInteractedWithTargetActor = false;

	if (CanInteractWithTargetActor())
	{
		bInteractedWithTargetActor = true;
		InteractWithTargetActor();
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	AAIController* AIController = GetAIController();
	AIController->ReceiveMoveCompleted.AddDynamic(this, &URPG01_CharacterAction_Stride::OnPathMoveCompleted);

	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(this);
	if (EncounterComponent->IsEncounterActive())
	{
		bCommittedCost = false;

		StartMovementAlongPath();
	}
	else
	{
		StartMovement();
	}
}

void URPG01_CharacterAction_Stride::EndAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	bool bReplicateEndAbility, 
	bool bWasCancelled)
{
	// Do before super call because OnAbilityEnded event happens in the super call, potentially starting another stride
	AAIController* AIController = GetAIController();
	if (AIController)
	{
		AIController->ReceiveMoveCompleted.RemoveDynamic(this, &URPG01_CharacterAction_Stride::OnPathMoveCompleted);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (!bInteractedWithTargetActor && CanInteractWithTargetActor())
	{
		InteractWithTargetActor();
	}

	SetCameraFollowCharacter(false);
}

bool URPG01_CharacterAction_Stride::CheckCost(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	const bool bCanPayCost = Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags);
	if (bCanPayCost)
	{
		return true;
	}

	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(this);
	if (EncounterComponent->IsEncounterActive())
	{
		return GetRemainingMovementDistance() > 0.f;
	}

	return false;
}

void URPG01_CharacterAction_Stride::StartMovement()
{
	AAIController* AIController = GetAIController();

	const FVector TargetLocation = EventHitResult.ImpactPoint;

	FAIMoveRequest MoveRequest;
	FNavPathSharedPtr NavPathPtr;
	if (!URPG01_NavigationStatics::FindPathToTargetLocation(AIController, TargetLocation, MoveRequest, NavPathPtr))
	{
		K2_CancelAbility();
		return;
	}

	AIController->RequestMove(MoveRequest, NavPathPtr);

}

void URPG01_CharacterAction_Stride::StartMovementAlongPath()
{	
	const int32 RemainingActions = GetRemainingActions();
	const float RemainingMovementDistance = GetRemainingMovementDistance();

	const float OwnerSpeed = SheetComponent->GetSpeedInMeters();
	const float TotalPossibleDistance = RemainingMovementDistance + RemainingActions * OwnerSpeed;

	AAIController* AIController = GetAIController();

	FAIMoveRequest MoveRequest;
	FNavPathSharedPtr NavPathPtr;
	if (!IsOwnerControlledByAI())
	{
		MoveRequest = SelectionSubsystem->GetMoveRequest();
		NavPathPtr = SelectionSubsystem->GetNavPathSharedPtr();

		URPG01_NavigationStatics::LimitPathToLength(AIController, MoveRequest, TotalPossibleDistance, NavPathPtr);
	}
	else
	{
		if (!URPG01_NavigationStatics::FindPathToTargetLocation(AIController, EventHitResult.ImpactPoint, MoveRequest, NavPathPtr, TotalPossibleDistance))
		{
			K2_CancelAbility();
			return;
		}
	}

	if (!ensure(NavPathPtr) || !ensure(!NavPathPtr->GetPathPoints().IsEmpty()))
	{
		K2_CancelAbility();
		return;
	}

	const float ActualDistance = NavPathPtr->GetLength();

	int32 PathActionCost = 0;
	if (ActualDistance > RemainingMovementDistance)
	{
		const float RawActionCost = (ActualDistance - RemainingMovementDistance) / OwnerSpeed;
		PathActionCost = FMath::CeilToInt32(RawActionCost);
		PathActionCost = FMath::Min(PathActionCost, RemainingActions);
	}

	for (int32 Index = 0; Index < PathActionCost; Index++)
	{
		if (!ensure(K2_CommitAbility()))
		{
			K2_CancelAbility();
			return;
		}
	}

	const int32 PaidActions = RemainingActions - GetRemainingActions();

	const float NewRemainingMovementDistance = RemainingMovementDistance + (OwnerSpeed * PaidActions) - ActualDistance;

	if (!IsOwnerControlledByAI())
	{
		SelectionSubsystem->SetRemainingValidPathLength(NewRemainingMovementDistance);
	}

	SetRemainingMovementDistance(NewRemainingMovementDistance);

	SetCameraFollowCharacter(true);
	AIController->RequestMove(MoveRequest, NavPathPtr);
}

void URPG01_CharacterAction_Stride::OnMoveTaskFinished(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController)
{
	K2_EndAbility();
}

void URPG01_CharacterAction_Stride::OnPathMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result)
{
	if (!IsOwnerControlledByAI())
	{
		const float RemainingMovementDistance = GetRemainingMovementDistance();
		if (RemainingMovementDistance > 0.f)
		{
			SelectionSubsystem->SetRemainingValidPathLength(RemainingMovementDistance);
		}
	}
		
	K2_EndAbility();
}

float URPG01_CharacterAction_Stride::GetRemainingMovementDistance() const
{
	bool bDummy;
	return ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetRemainingMovementAttribute(), bDummy);
}

void URPG01_CharacterAction_Stride::SetRemainingMovementDistance(const float NewValue) const
{
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetRemainingMovementAttribute(), EGameplayModOp::Override, NewValue);
}

bool URPG01_CharacterAction_Stride::CanInteractWithTargetActor() const
{
	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();

	AActor* TargetActor = EventHitResult.GetActor();

	if (ARPG01_Character_Base* TargetCharacter = Cast<ARPG01_Character_Base>(TargetActor))
	{
		if (!TargetCharacter->IsAlive())
		{
			return false;
		}

		if (FGenericTeamId::GetAttitude(OwnerCharacter, TargetCharacter) == ETeamAttitude::Hostile)
		{
			const bool bWithinRange = URPG01_GameplayStatics::IsInWeaponRange(OwnerCharacter, OwnerCharacter, TargetCharacter, RPG01::ITEM::SLOT::MainHand);
			return bWithinRange;
		}
		else
		{
			const bool bWithinRange = URPG01_GameplayStatics::IsInInteractRange(OwnerCharacter, OwnerCharacter, TargetCharacter);
			return bWithinRange;
		}
	}
	
	return false;
}

void URPG01_CharacterAction_Stride::InteractWithTargetActor()
{
	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();

	AActor* TargetActor = EventHitResult.GetActor();

	//send event based on class
	FGameplayTag EventTag;
	if (ARPG01_Character_Base* TargetCharacter = Cast<ARPG01_Character_Base>(TargetActor))
	{
		if (FGenericTeamId::GetAttitude(OwnerCharacter, TargetCharacter) == ETeamAttitude::Hostile)
		{
			EventTag = RPG01::EVENT::Ability_Strike_MainHand;
		}
	}

	FGameplayEventData Payload;
	Payload.TargetData.Add(new FGameplayAbilityTargetData_SingleTargetHit(EventHitResult));
	SendGameplayEvent(EventTag, Payload);
}
