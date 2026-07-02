// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "RPG01_AbilityStatics.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;

UCLASS()
class RPG01_API URPG01_AbilityStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable)
	static bool ApplyDamageEffectToTarget(
		UAbilitySystemComponent* SourceASC,
		UAbilitySystemComponent* TargetASC,
		TSubclassOf<UGameplayEffect> EffectClass,
		TMap<FGameplayTag, int32> DamagePerType
	);

};
