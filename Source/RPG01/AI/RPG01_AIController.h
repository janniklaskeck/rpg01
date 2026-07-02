// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "RPG01_AIController.generated.h"

class UPathFollowingComponent;
class ARPG01_Character_Base;
class URPG01_AIBehaviorComponent;
class URPG01_AIBehavior_ProfileDataAsset;

UCLASS(abstract)
class ARPG01_AIController : public AAIController
{
	GENERATED_BODY()

public:

	ARPG01_AIController();

	virtual void OnPossess(APawn* InPawn);

	void SetBehaviorProfile(URPG01_AIBehavior_ProfileDataAsset* NewAIBehaviorProfile);

public:

	UFUNCTION(BlueprintPure, Category = "RPG01")
	const TArray<ARPG01_Character_Base*> GetPerceivedCharacters() const;

private:

	UFUNCTION()
	void OnActorPerceived(AActor* Actor, FAIStimulus Stimulus);

	UFUNCTION()
	void OnActorForgotten(AActor* Actor);

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_AIBehaviorComponent> BehaviorComponent;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	TSubclassOf<URPG01_AIBehaviorComponent> BehaviorComponentClass;

protected:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> ControlledCharacter;

	// Current actively perceived characters
	UPROPERTY(Transient)
	TArray<ARPG01_Character_Base*> PerceivedCharacters;

	// Previously perceived characters
	UPROPERTY(Transient)
	TArray<ARPG01_Character_Base*> PerceivedCharacterHistory;

};
