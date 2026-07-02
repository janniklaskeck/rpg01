// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/Effect/RPG01_DamageGameplayEffect.h"

void URPG01_DamageGameplayEffect::SetDamagePerType(const TMap<FGameplayTag, int32> DamagePerType)
{
	DamagePerTypeMap = DamagePerType;
}

const TMap<FGameplayTag, int32>& URPG01_DamageGameplayEffect::GetDamagePerType() const
{
	return DamagePerTypeMap;
}
