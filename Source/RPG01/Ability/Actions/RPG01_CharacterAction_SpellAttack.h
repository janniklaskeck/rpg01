// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Ability/RPG01_GameplayAbility_CharacterAction.h"
#include "Character/Data/RPG01_CharacterData_Types.h"
#include "Tags/RPG01_GameplayTags.h"
#include "RPG01_CharacterAction_SpellAttack.generated.h"

UENUM(BlueprintType)
enum class ERPG01_SpellAttackType : uint8
{
	Attack = 0,
	Attack_SavingThrow,
	Area,
};

class URPG01_DamageGameplayEffect;

UCLASS()
class RPG01_API URPG01_CharacterAction_SpellAttack : public URPG01_GameplayAbility_CharacterAction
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


protected:

	virtual void OnSelectionCompleted_Implementation(const FHitResult& SelectionHitResult, const bool bInRange) override;

	virtual void OnDiceRollCompleted_Implementation(const FRPG01_DiceRollParams& Params) override;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	TSubclassOf<URPG01_DamageGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01", meta = (Categories = "RPG01.Damage.Type"))
	FGameplayTag DamageType = RPG01::DAMAGE_TYPE::Fire;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	int32 DamageDieCount = 1;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	ERPG01_DieSize DamageDieSize = ERPG01_DieSize::D4;
};
