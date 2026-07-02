// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "RPG01_AIBehavior_Base.h"
#include "AITypes.h"
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "RPG01_AIBehavior_DefaultActions.generated.h"

struct FAbilityEndedData;
class ARPG01_Character_Base;

UCLASS()
class URPG01_AIBehavior_EndTurn : public URPG01_AIBehavior_Base
{
	GENERATED_BODY()

	URPG01_AIBehavior_EndTurn();

public:

	virtual float CalculateScore() override;

	virtual void Execute() override;

};

UCLASS()
class URPG01_AIBehavior_StrideAndStrikeTarget : public URPG01_AIBehavior_CharacterAction
{
	GENERATED_BODY()

public:

	virtual float CalculateScore() override;

	virtual void Execute() override;

private:

	virtual void OnExecutionFinished(const bool bWasCancelled) override;

	void OnAbilityEnded(const FAbilityEndedData& AbilityData);

	void StrikeTarget();

private:

	UPROPERTY(EditAnywhere)
	FGameplayTag WeaponSlotTag;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> DistanceModifierCurve;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> ActionModifierCurve;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> TargetCharacter;

	bool bHasToMove = false;
	FVector TargetLocation = FVector::ZeroVector;

	FDelegateHandle Handle;

};

UCLASS()
class URPG01_AIBehavior_StrideToTarget : public URPG01_AIBehavior_CharacterAction
{
	GENERATED_BODY()

public:

	virtual float CalculateScore() override;

	virtual void Execute() override;

private:

	virtual void OnExecutionFinished(const bool bWasCancelled) override;

	void OnAbilityEnded(const FAbilityEndedData& AbilityData);void StrikeTarget();

private:

	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> DistanceModifierCurve;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> ActionModifierCurve;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> TargetCharacter;

	bool bHasToMove = false;
	FVector TargetLocation = FVector::ZeroVector;

	FDelegateHandle Handle;

};
