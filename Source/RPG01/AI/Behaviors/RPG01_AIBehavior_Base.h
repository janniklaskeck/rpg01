// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "AI/RPG01_AIBehaviorComponent.h"
#include "RPG01_AIBehavior_Base.generated.h"

class ARPG01_Character_Base;
class ARPG01_AIController;

UCLASS(EditInlineNew, DefaultToInstanced, Blueprintable, BlueprintType, abstract)
class URPG01_AIBehavior_Base : public UObject
{
	GENERATED_BODY()

public:

	void Init(URPG01_AIBehaviorComponent* InBehaviorComponent);

	virtual void Execute() {}

	virtual float CalculateScore() 
	{
		return -1.f;
	}

	// Should be called from outside to cancel this behavior in whatever state it may be
	void CancelBehavior();

protected:

	// Called first in FinishExecute, do potential cleanup here
	virtual void OnExecutionFinished(const bool bWasCancelled) {}

	void FinishExecute(const bool bWasSuccessful);

	inline ARPG01_Character_Base* GetControlledCharacter() const
	{
		return BehaviorComponent->ControlledCharacter;
	}

protected:

	// Allows prioritization of specific behaviors, eg. attack is preferred over defense
	UPROPERTY(EditAnywhere)
	float StaticScoreModifier = 1.f;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_AIBehaviorComponent> BehaviorComponent;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_AIController> AIController;

};

UCLASS(abstract)
class URPG01_AIBehavior_CharacterAction : public URPG01_AIBehavior_Base
{
	GENERATED_BODY()

public:


};
