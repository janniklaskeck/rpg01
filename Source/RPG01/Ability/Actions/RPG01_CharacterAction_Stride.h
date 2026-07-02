// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Ability/RPG01_GameplayAbility_CharacterAction.h"
#include "Navigation/PathFollowingComponent.h"
#include "AITypes.h"
#include "AIController.h"
#include "RPG01_CharacterAction_Stride.generated.h"

class ARPG01_PathPreviewActor;
class UAITask_MoveTo;


UCLASS()
class RPG01_API URPG01_CharacterAction_Stride : public URPG01_GameplayAbility_CharacterAction
{
	GENERATED_BODY()
	
	URPG01_CharacterAction_Stride();

public:

	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer* SourceTags,
		const FGameplayTagContainer* TargetTags,
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual bool ShouldAbilityRespondToEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* Payload) const override;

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

	virtual bool CheckCost(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

protected:

	void StartMovement();

	void StartMovementAlongPath();

	UFUNCTION()
	void OnMoveTaskFinished(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);

	UFUNCTION()
	void OnPathMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result);

	float GetRemainingMovementDistance() const;

	void SetRemainingMovementDistance(const float NewValue) const;

	bool CanInteractWithTargetActor() const;

	void InteractWithTargetActor();

protected:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	TSubclassOf<ARPG01_PathPreviewActor> PathPreviewActorClass;

	UPROPERTY(Transient)
	TObjectPtr<UAITask_MoveTo> MoveToTask;

	UPROPERTY(Transient)
	FGameplayEventData EventPayloadData;

	FHitResult EventHitResult;

	bool bCommittedCost = false;
	bool bInteractedWithTargetActor = false;
};
