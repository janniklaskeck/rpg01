// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "RPG01_DamageGameplayEffect.generated.h"

UCLASS()
class RPG01_API URPG01_DamageGameplayEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:

	void SetDamagePerType(const TMap<FGameplayTag, int32> DamagePerTypeMap);

	const TMap<FGameplayTag, int32>& GetDamagePerType() const;

protected:

	TMap<FGameplayTag, int32> DamagePerTypeMap;
};
