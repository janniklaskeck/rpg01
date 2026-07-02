// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "RPG01_GameplayAbility_Base.h"
#include "RPG01_GameplayAbility_HitReaction.generated.h"

class ARPG01_Character_Base;
class UAbilityTask_PlayMontageAndWait;

UCLASS()
class RPG01_API URPG01_GameplayAbility_HitReaction : public URPG01_GameplayAbility_Base
{
	GENERATED_BODY()
public:

	URPG01_GameplayAbility_HitReaction();

public:

	bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer* SourceTags, 
		const FGameplayTagContainer* TargetTags, 
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

	void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	void EndAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		bool bReplicateEndAbility, 
		bool bWasCancelled) override;

private:

	UAnimMontage* GetMontage() const;

	void PlayMontage();

	UFUNCTION()
	void OnMontageCompleted();

private:

	UPROPERTY(Transient)
	TObjectPtr<UAbilityTask_PlayMontageAndWait> MontageTask;

};
