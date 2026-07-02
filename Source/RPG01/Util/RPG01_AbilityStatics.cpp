// Copyright (c) 2026, Jan-Niklas Keck


#include "Util/RPG01_AbilityStatics.h"
#include "AbilitySystemComponent.h"

bool URPG01_AbilityStatics::ApplyDamageEffectToTarget(
	UAbilitySystemComponent* SourceASC, 
	UAbilitySystemComponent* TargetASC, 
	TSubclassOf<UGameplayEffect> EffectClass, 
	TMap<FGameplayTag, int32> DamagePerType)
{
	if (!SourceASC || !TargetASC || !EffectClass || DamagePerType.IsEmpty())
	{
		return false;
	}

	FGameplayEffectSpecHandle Handle = SourceASC->MakeOutgoingSpec(EffectClass, 1.f, SourceASC->MakeEffectContext());

	for (const TPair<FGameplayTag, int32> Pair : DamagePerType)
	{
		Handle.Data->SetSetByCallerMagnitude(Pair.Key, Pair.Value);
	}

	SourceASC->ApplyGameplayEffectSpecToTarget(*Handle.Data, TargetASC);

	return true;
}
