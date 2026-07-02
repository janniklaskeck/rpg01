// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Ability/RPG01_GameplayAbility_CharacterAction.h"
#include "RPG01_CharacterAction_Strike.generated.h"

class URPG01_DamageGameplayEffect;

UCLASS()
class RPG01_API URPG01_CharacterAction_Strike : public URPG01_GameplayAbility_CharacterAction
{
	GENERATED_BODY()
	
public:

	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer* SourceTags,
		const FGameplayTagContainer* TargetTags,
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual bool ShouldAbilityRespondToEvent(
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayEventData* Payload) const override;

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


protected:

	virtual void OnDiceRollCompleted_Implementation(const FRPG01_DiceRollParams& Params) override;

	FGameplayTag GetWeaponSlotTag() const;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	TSubclassOf<URPG01_DamageGameplayEffect> DamageEffectClass;

	FGameplayTag EventTag;

	bool bIsRollingAttack = false;
};
