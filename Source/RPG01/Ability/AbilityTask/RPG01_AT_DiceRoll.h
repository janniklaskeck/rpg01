// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Core/Subsystem/RPG01_DiceRollSubsystem.h"
#include "RPG01_AT_DiceRoll.generated.h"

UCLASS()
class RPG01_API URPG01_AT_DiceRoll : public UAbilityTask
{
	GENERATED_BODY()
public:

	UPROPERTY(BlueprintAssignable)
	URPG01_DiceRollSubsystem::FDiceRollCompleteDelegate OnDiceRollCompleted;

	UFUNCTION()
	void OnDiceRollCallback(const FRPG01_DiceRollParams& Result);

	/** Apply force to character's movement */
	UFUNCTION(BlueprintCallable, Category = "RPG01|Ability|Tasks", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static URPG01_AT_DiceRoll* RollDice(UGameplayAbility* OwningAbility, FName TaskInstanceName, const FRPG01_DiceRollParams& Params);

	virtual void Activate() override;

private:

	FRPG01_DiceRollParams Params;
};
