// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "RPG01_AT_RotateToTarget.generated.h"

class ARPG01_Character_Base;

UCLASS()
class RPG01_API URPG01_AT_RotateToTarget : public UAbilityTask
{
	GENERATED_BODY()

public:

	URPG01_AT_RotateToTarget();

	UFUNCTION(BlueprintCallable, Category = "RPG01|Ability|Tasks", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static URPG01_AT_RotateToTarget* RotateTowardsTarget(UGameplayAbility* OwningAbility, FName TaskInstanceName, ARPG01_Character_Base* TargetCharacter, const float Duration = 1.f);

	virtual void Activate() override;

	void TickTask(float DeltaTime) override;

private:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> TargetCharacter;

	float Duration = 0.f;
	float Timer = 0.f;

	float InterpolationSpeedOwner = 0.f;
	float InterpolationSpeedTarget = 0.f;

	FRotator RotationToTarget = FRotator::ZeroRotator;
	FRotator RotationToOwner = FRotator::ZeroRotator;

};
