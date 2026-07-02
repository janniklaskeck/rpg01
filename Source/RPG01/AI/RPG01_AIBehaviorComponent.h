// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_AIBehaviorComponent.generated.h"

class ARPG01_AIController;
class ARPG01_Character_Base;
class URPG01_AIBehavior_Base;
class ANavigationData;
class URPG01_AIBehavior_ProfileDataAsset;

UCLASS(BlueprintType, Blueprintable)
class URPG01_AIBehaviorComponent : public UActorComponent
{
	GENERATED_BODY()

	friend class URPG01_AIBehavior_Base;

public:

	URPG01_AIBehaviorComponent();

	virtual void BeginPlay() override;

public:

	ARPG01_Character_Base* GetCurrentTarget() const
	{
		return TargetCharacter;
	}

	void SetTargetCharacter(ARPG01_Character_Base* NewTarget)
	{
		TargetCharacter = NewTarget;
	}

	FVector GetTargetLocation() const
	{
		return TargetLocation;
	}

	void SetTargetLocation(const FVector NewTargetLocation)
	{
		TargetLocation = NewTargetLocation;
	}

	TArray<ARPG01_Character_Base*> GetPotentialTargets() const;

	void SetAIBehaviorProfile(URPG01_AIBehavior_ProfileDataAsset* NewAIBehaviorProfile);

protected:

	UFUNCTION()
	void OnActivated(UActorComponent* Component, bool bReset);
	
	UFUNCTION()
	void OnDeactivated(UActorComponent* Component);

	void BindToEvents();
	void UnbindFromEvents();

	URPG01_AIBehavior_Base* SelectNextBehavior() const;

	void ExecuteNextBehavior();

	void OnBehaviorFinishedExecution(URPG01_AIBehavior_Base* Behavior);

	void CancelActiveBehaviors();

protected:

	UFUNCTION()
	void OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

	UFUNCTION()
	virtual void OnEncounterStarted();

	UFUNCTION()
	virtual void OnEncounterEnded();

	UFUNCTION()
	virtual void OnEncounterTurnStarted();

	UFUNCTION()
	virtual void OnEncounterTurnEnded();

	UFUNCTION()
	void OnNavSystemRebuildFinished(ANavigationData* NavData);

protected:

	UPROPERTY(VisibleAnywhere, Transient)
	TObjectPtr<URPG01_AIBehavior_ProfileDataAsset> AIBehaviorProfile;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_AIController> AIController;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> ControlledCharacter;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> TargetCharacter;

	FVector TargetLocation = FVector::ZeroVector;

	bool bTurnActive = false;
	bool bEnableAIBehaviors = true;

};
