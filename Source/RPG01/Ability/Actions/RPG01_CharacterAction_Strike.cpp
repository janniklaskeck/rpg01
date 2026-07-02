// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/Actions/RPG01_CharacterAction_Strike.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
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
#include "../AbilityTask/RPG01_AT_RotateToTarget.h"

bool URPG01_CharacterAction_Strike::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayTagContainer* SourceTags, 
	const FGameplayTagContainer* TargetTags, 
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

bool URPG01_CharacterAction_Strike::ShouldAbilityRespondToEvent(
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayEventData* Payload) const
{
	if (!Super::ShouldAbilityRespondToEvent(ActorInfo, Payload))
	{
		return false;
	}

	if (Payload->TargetData.Num() == 0 || !Payload->TargetData.Get(0)->GetHitResult() || !Payload->TargetData.Get(0)->GetHitResult()->GetActor())
	{
		return false;
	}

	ARPG01_Character_Base* TargetCharacter = Cast<ARPG01_Character_Base>(Payload->TargetData.Get(0)->GetHitResult()->GetActor());
	if (!TargetCharacter->IsAlive())
	{
		return false;
	}

	return true;
}

void URPG01_CharacterAction_Strike::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!TriggerEventData || TriggerEventData->TargetData.Num() != 1)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();

	const bool bIsInRange = true;
	if (!bIsInRange)
	{

		return;
	}

	if (!K2_CommitAbility())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	EventTag = TriggerEventData->EventTag;

	ARPG01_Character_Base* TargetCharacter = Cast<ARPG01_Character_Base>(TriggerEventData->TargetData.Get(0)->GetHitResult()->GetActor());

	URPG01_InventoryItemInstance* EquippedWeaponItem = OwnerCharacter->GetCharacterInventoryComponent()->GetEquippedItem(GetWeaponSlotTag());

	bIsRollingAttack = true;
	DiceRollSubsystem->RollWeaponAttack(OwnerCharacter, TargetCharacter, EquippedWeaponItem);

	URPG01_AT_RotateToTarget* RotateTask = URPG01_AT_RotateToTarget::RotateTowardsTarget(this, "URPG01_CharacterAction_Strike::ActivateAbility", TargetCharacter, 0.5f);
	RotateTask->ReadyForActivation();
}

void URPG01_CharacterAction_Strike::EndAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	bool bReplicateEndAbility, 
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

}

FGameplayTag URPG01_CharacterAction_Strike::GetWeaponSlotTag() const
{
	if (EventTag == RPG01::EVENT::Ability_Strike_MainHand)
	{
		return RPG01::ITEM::SLOT::MainHand;
	}
	else if (EventTag == RPG01::EVENT::Ability_Strike_OffHand)
	{
		return RPG01::ITEM::SLOT::OffHand;
	}

	ensure(false);
	return FGameplayTag::EmptyTag;
}

void URPG01_CharacterAction_Strike::OnDiceRollCompleted_Implementation(const FRPG01_DiceRollParams& Params)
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

		URPG01_InventoryItemInstance* EquippedWeaponItem = OwnerCharacter->GetCharacterInventoryComponent()->GetEquippedItem(GetWeaponSlotTag());

		bIsRollingAttack = false;
		const int32 WeaponDamage = DiceRollSubsystem->RollWeaponDamage(OwnerCharacter, TargetCharacter, EquippedWeaponItem);

		TMap<FGameplayTag, int32> DamageMap;
		DamageMap.Add({ EquippedWeaponItem->GetWeaponItemData()->DamageType, WeaponDamage });

		URPG01_AbilityStatics::ApplyDamageEffectToTarget(GetAbilitySystemComponentFromActorInfo(), TargetCharacter->GetAbilitySystemComponent(), DamageEffectClass, DamageMap);
	}

	UAnimMontage* StrikeMontage = OwnerCharacter->GetCharacterAnimations()->GetRandomMainHandStrikeMontage();
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "URPG01_CharacterAction_Strike::OnDiceRollCompleted_Implementation", StrikeMontage);
	MontageTask->OnCompleted.AddDynamic(this, &URPG01_CharacterAction_Strike::K2_EndAbility);
	MontageTask->OnInterrupted.AddDynamic(this, &URPG01_CharacterAction_Strike::K2_EndAbility);
	MontageTask->OnBlendOut.AddDynamic(this, &URPG01_CharacterAction_Strike::K2_EndAbility);
	MontageTask->ReadyForActivation();
}
