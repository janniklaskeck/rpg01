// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"

#include "Ability/RPG01_GameplayAbility_CharacterAction.h"

#include "RPG01_GameplayAbility_CharacterReaction.generated.h"

UENUM(BlueprintType)
enum class ERPG01_ReactionTrigger : uint8
{
	None = 0,
	PreAttack,
	PostAttack,
	OnHit
};

UCLASS()
class RPG01_API URPG01_GameplayAbility_CharacterReaction : public URPG01_GameplayAbility_CharacterAction
{
	GENERATED_BODY()
public:

	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags,
		const FGameplayTagContainer* TargetTags,
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	virtual bool CommitAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		OUT FGameplayTagContainer* OptionalRelevantTags) override;

protected:

	virtual void BindToTrigger();

	virtual void UnbindFromTrigger();

	virtual bool ShouldTrigger() const 
	{
		return true;
	}
};
