// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_GameplayAbility_CharacterReaction.h"
#include "Util/RPG01_GameplayStatics.h"

bool URPG01_GameplayAbility_CharacterReaction::CanActivateAbility(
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

void URPG01_GameplayAbility_CharacterReaction::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);


}

void URPG01_GameplayAbility_CharacterReaction::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);


}

bool URPG01_GameplayAbility_CharacterReaction::CommitAbility(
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

	return true;
}

void URPG01_GameplayAbility_CharacterReaction::BindToTrigger()
{

}

void URPG01_GameplayAbility_CharacterReaction::UnbindFromTrigger()
{

}
