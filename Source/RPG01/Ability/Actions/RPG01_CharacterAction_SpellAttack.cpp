// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/Actions/RPG01_CharacterAction_SpellAttack.h"

#include "Ability/Effect/RPG01_DamageGameplayEffect.h"
#include "Ability/RPG01_AbilitySystemComponent.h"
#include "Character/Data/RPG01_CharacterData_Animations.h"
#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Core/Subsystem/RPG01_DiceRollSubsystem.h"
#include "Inventory/RPG01_InventoryComponent_Character.h"
#include "Inventory/RPG01_InventoryItem.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_AbilityStatics.h"
#include "Ability/AbilityTask/RPG01_AT_RotateToTarget.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

bool URPG01_CharacterAction_SpellAttack::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayTagContainer* SourceTags, 
	const FGameplayTagContainer* TargetTags, 
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

void URPG01_CharacterAction_SpellAttack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

}

void URPG01_CharacterAction_SpellAttack::EndAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	bool bReplicateEndAbility, 
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

}

void URPG01_CharacterAction_SpellAttack::OnDiceRollCompleted_Implementation(const FRPG01_DiceRollParams& Params)
{
	Super::OnDiceRollCompleted_Implementation(Params);

	if (Params.RollType != ERPG01_DiceRollType::Check)
	{
		return;
	}

	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();
	if (Params.DegreeOfSuccess == ERPG01_DegreeOfSuccess::Success || Params.DegreeOfSuccess == ERPG01_DegreeOfSuccess::CriticalSucces)
	{
		ARPG01_Character_Base* TargetCharacter = Cast<ARPG01_Character_Base>(Params.Target.Get());

		const int32 Damage = DiceRollSubsystem->RollSpellDamage(OwnerCharacter, TargetCharacter, DamageDieSize, DamageDieCount);

		TMap<FGameplayTag, int32> DamageMap;
		DamageMap.Add({ DamageType, Damage });

		URPG01_AbilityStatics::ApplyDamageEffectToTarget(GetAbilitySystemComponentFromActorInfo(), TargetCharacter->GetAbilitySystemComponent(), DamageEffectClass, DamageMap);
	}

	UAnimMontage* RandomMontage = OwnerCharacter->GetCharacterAnimations()->GetRandomSpellAttackMontage();

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "URPG01_CharacterAction_SpellAttack::OnDiceRollCompleted_Implementation", RandomMontage);
	MontageTask->OnCompleted.AddDynamic(this, &URPG01_CharacterAction_SpellAttack::K2_EndAbility);
	MontageTask->OnInterrupted.AddDynamic(this, &URPG01_CharacterAction_SpellAttack::K2_EndAbility);
	MontageTask->OnBlendOut.AddDynamic(this, &URPG01_CharacterAction_SpellAttack::K2_EndAbility);
	MontageTask->ReadyForActivation();
}

void URPG01_CharacterAction_SpellAttack::OnSelectionCompleted_Implementation(const FHitResult& SelectionHitResult, const bool bInRange)
{
	Super::OnSelectionCompleted_Implementation(SelectionHitResult, bInRange);

	ARPG01_Character_Base* TargetCharacter = Cast<ARPG01_Character_Base>(SelectionHitResult.GetActor());

	if (!IsValid(TargetCharacter))
	{
		K2_CancelAbility();
		return;
	}

	if (!K2_CommitAbility())
	{
		K2_CancelAbility();
		return;
	}

	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();

	URPG01_AT_RotateToTarget* RotateTask = URPG01_AT_RotateToTarget::RotateTowardsTarget(this, "URPG01_CharacterAction_Strike::ActivateAbility", TargetCharacter, 0.5f);
	RotateTask->ReadyForActivation();

	DiceRollSubsystem->RollSpellAttack(OwnerCharacter, TargetCharacter);
}
