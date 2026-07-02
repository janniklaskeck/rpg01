// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Ability/RPG01_GameplayAbility_Base.h"
#include "RPG01_GameplayAbility_ActionSelector.generated.h"


UCLASS()
class RPG01_API URPG01_GameplayAbility_ActionSelector : public URPG01_GameplayAbility_Base
{
	GENERATED_BODY()

public:

	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer* SourceTags,
		const FGameplayTagContainer* TargetTags,
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual bool ShouldAbilityRespondToEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* Payload) const override;


	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		const FGameplayEventData* TriggerEventData) override;
};
