// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_GameplayAbility_CharacterAction.h"

#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterAttributeSet.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Core/RPG01_EncounterComponent.h"
#include "Core/Subsystem/RPG01_DiceRollSubsystem.h"
#include "Player/RPG01_PlayerCameraManager.h"
#include "Player/RPG01_PlayerController.h"
#include "RPG01_AbilitySystemComponent.h"
#include "RPG01_CharacterActionDataAsset.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_GameplayStatics.h"

URPG01_GameplayAbility_CharacterAction::URPG01_GameplayAbility_CharacterAction()
{
	ActivationOwnedTags.AddTag(RPG01::STATE::Ability_Action_Active);
}

bool URPG01_GameplayAbility_CharacterAction::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	const bool bCanActivate = Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
	if (!bCanActivate)
	{
		return false;
	}

	return true;
}

void URPG01_GameplayAbility_CharacterAction::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (bSetSelectionState && !IsOwnerControlledByAI())
	{
		SelectionSubsystem->SetSelectionState(AbilitySelectionState, AbilitySelectionRange, bVisualizeSelectionRange, bDoSelectionAttitudeCheck, RequiredSelectionAttitude);
		SelectionSubsystem->OnSelectionCompleted.AddDynamic(this, &URPG01_GameplayAbility_CharacterAction::OnSelectionCompleted);
	}

	if (bBindToDiceRollEvents)
	{
		DiceRollSubsystem->OnDiceRollCompleted.AddDynamic(this, &URPG01_GameplayAbility_CharacterAction::OnDiceRollCompleted);
	}
}

void URPG01_GameplayAbility_CharacterAction::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	if (IsValid(DiceRollSubsystem) && bBindToDiceRollEvents)
	{
		DiceRollSubsystem->OnDiceRollCompleted.RemoveDynamic(this, &URPG01_GameplayAbility_CharacterAction::OnDiceRollCompleted);
	}

	if (bSetSelectionState && !IsOwnerControlledByAI())
	{
		SelectionSubsystem->ResetSelectionState();
		SelectionSubsystem->OnSelectionCompleted.RemoveDynamic(this, &URPG01_GameplayAbility_CharacterAction::OnSelectionCompleted);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool URPG01_GameplayAbility_CharacterAction::CommitAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	OUT FGameplayTagContainer* OptionalRelevantTags)
{
	const bool bCanCommit = Super::CommitAbility(Handle, ActorInfo, ActivationInfo, OptionalRelevantTags);
	if (!bCanCommit)
	{
		return false;
	}

	if (bResetRemainingMovementOnCommit)
	{
		ResetRemainingMovement();
	}

	return true;
}

void URPG01_GameplayAbility_CharacterAction::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	CharacterAction = Cast<URPG01_CharacterActionDataAsset>(Spec.SourceObject);

	ASC = Cast<URPG01_AbilitySystemComponent>(ActorInfo->AbilitySystemComponent.Get());
	SelectionSubsystem = URPG01_GameplayStatics::GetSelectionSubsystem(this);
	DiceRollSubsystem = URPG01_GameplayStatics::GetDiceRollSubsystem(this);

	SheetComponent = Cast<ARPG01_Character_Base>(ActorInfo->AvatarActor.Get())->GetCharacterSheetComponent();
}

bool URPG01_GameplayAbility_CharacterAction::CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(this);
	if (!EncounterComponent->IsEncounterActive())
	{
		return true;
	}

	const bool bCanPayCost = Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags);
	return bCanPayCost;
}

URPG01_CharacterActionDataAsset* URPG01_GameplayAbility_CharacterAction::GetCharacterActionData() const
{
	return CharacterAction;
}

AAIController* URPG01_GameplayAbility_CharacterAction::GetAIController() const
{
	return GetOwnerCharacter()->GetController<AAIController>();
}

int32 URPG01_GameplayAbility_CharacterAction::GetRemainingActions() const
{
	bool bDummy;
	return ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetActionsAttribute(), bDummy);
}

int32 URPG01_GameplayAbility_CharacterAction::GetRemainingReactions() const
{
	bool bDummy;
	return ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetReactionsAttribute(), bDummy);
}

void URPG01_GameplayAbility_CharacterAction::ResetRemainingMovement()
{
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetRemainingMovementAttribute(), EGameplayModOp::Override, 0.f);
}

void URPG01_GameplayAbility_CharacterAction::SetCameraFollowCharacter(const bool bFollowCharacter)
{
	if (!IsLocallyControlled())
	{
		return;
	}

	ARPG01_Character_Base* CharacterToFollow = bFollowCharacter ? GetOwnerCharacter() : nullptr;
	URPG01_GameplayStatics::FollowCameraOnCharacter(this, CharacterToFollow);
}

void URPG01_GameplayAbility_CharacterAction::OnSelectionCompleted_Implementation(const FHitResult& SelectionHitResult, const bool bInRange)
{

}

void URPG01_GameplayAbility_CharacterAction::OnDiceRollCompleted_Implementation(const FRPG01_DiceRollParams& Params)
{
	if (bEndAbilityAfterDiceRoll)
	{
		K2_EndAbility();
	}
}
