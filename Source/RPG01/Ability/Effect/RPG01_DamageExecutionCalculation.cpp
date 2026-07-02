// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/Effect/RPG01_DamageExecutionCalculation.h"
#include "Character/RPG01_CharacterAttributeSet.h"
#include "Tags/RPG01_GameplayTags.h"

// Declare the attributes to capture and define how we want to capture them from the Source and Target.
struct FRPG01_DamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(Damage);

	FRPG01_DamageStatics()
	{
		// Snapshot happens at time of GESpec creation

		// We're not capturing anything from the Source in this example, but there could be like AttackPower attributes that you might want.

		// Capture optional Damage set on the damage GE as a CalculationModifier under the ExecutionCalculation
		DEFINE_ATTRIBUTE_CAPTUREDEF(URPG01_CharacterAttributeSet, Damage, Source, true);
	}
};

static const FRPG01_DamageStatics& GetDamageStatics()
{
	static FRPG01_DamageStatics DamageStatics;
	return DamageStatics;
}

URPG01_DamageExecutionCalculation::URPG01_DamageExecutionCalculation()
{
	RelevantAttributesToCapture.Add(GetDamageStatics().DamageDef);
}

void URPG01_DamageExecutionCalculation::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	// Gather the tags from the source and target as that can affect which buffs should be used
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;

	float Damage = 0.f;

	// Physical damage
	{
		// We don't need to know if one of the damage types is not set
		constexpr bool bWarnIfNotFound = false;

		const float SlashingDamage = Spec.GetSetByCallerMagnitude(RPG01::DAMAGE_TYPE::Slashing, bWarnIfNotFound);
		const float SlashingResistance = 0.f;

		const float PiercingDamage = Spec.GetSetByCallerMagnitude(RPG01::DAMAGE_TYPE::Piercing, bWarnIfNotFound);
		const float PiercingResistance = 0.f;

		const float BludgeoningDamage = Spec.GetSetByCallerMagnitude(RPG01::DAMAGE_TYPE::Bludgeoning, bWarnIfNotFound);
		const float BludgeoningResistance = 0.f;

		// At least one of these should be over 0
		ensure(SlashingDamage > 0 || PiercingDamage > 0 || BludgeoningDamage > 0);

		float TotalPhysicalDamage = 
			FMath::Max(0, SlashingDamage - SlashingResistance) +
			FMath::Max(0, PiercingDamage - PiercingResistance) +
			FMath::Max(0, BludgeoningDamage - BludgeoningResistance);

		TotalPhysicalDamage = FMath::RoundHalfFromZero(TotalPhysicalDamage);

		Damage += TotalPhysicalDamage;
	}

	OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(GetDamageStatics().DamageProperty, EGameplayModOp::Additive, Damage));
}
