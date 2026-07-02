// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "Tickable.h"
#include "GenericTeamAgentInterface.h"
#include "Ability/Util/RPG01_PathPreviewActor.h"
#include "RPG01_SelectionSubsystem.generated.h"

class ARPG01_PlayerController;
class IRPG01_SelectionInterface;
class ADecalActor;
class ARPG01_Character_Base;
class ARPG01_PathPreviewActor;

UENUM(BlueprintType)
enum class ERPG01_SelectionState : uint8
{
	Default = 0,
	Character,
	Object,
	Location,
};

UCLASS()
class RPG01_API URPG01_SelectionSubsystem : public ULocalPlayerSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:

	virtual void PlayerControllerChanged(APlayerController* NewPlayerController) override;

	void Tick(float DeltaTime) override;

	TStatId GetStatId() const override;

public:

	UFUNCTION(BlueprintCallable)
	void SetSelectionState(
		const ERPG01_SelectionState NewState,
		const float SelectionRange = -1.f,
		const bool bVisualizeSelectionRange = false,
		const bool bDoCheckAttitude = false,
		const ETeamAttitude::Type InTargetAttitude = ETeamAttitude::Friendly);

	UFUNCTION(BlueprintCallable)
	void ResetSelectionState();

	UFUNCTION(BlueprintCallable)
	bool TrySelectTargetUnderCursor();

	UFUNCTION(BlueprintCallable)
	FHitResult GetSelectionHitResult();

	UFUNCTION(BlueprintCallable)
	bool SelectPlayerCharacter(ARPG01_Character_Base* Character);

	UFUNCTION(BlueprintPure)
	ARPG01_Character_Base* GetSelectedPlayerCharacter() const;

	UFUNCTION(BlueprintPure)
	AActor* GetHighlightedActor() const;

	UFUNCTION(BlueprintCallable)
	void SetRangeVisualizationEnabled(ARPG01_Character_Base* Character, const bool bEnabled, const float Distance);

public:

	void SetRemainingValidPathLength(const float NewLength);

	float GetPathForDistance(const float MaxDistance, TArray<FVector>& OutPathPoints) const;

	FNavPathSharedPtr GetNavPathSharedPtr() const;

	const FAIMoveRequest& GetMoveRequest() const;

private:

	bool TraceSelection(FHitResult& OutHitResult);

	void UpdateHighlightedActor();

	bool IsSelectionInRange() const;

	void SelectCharacter(ARPG01_Character_Base* Character);

private:
		
	void SpawnRangeVisualizationActor();

	void UpdateMovementPathPreview();

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSelectionCompleteDelegate, const FHitResult&, SelectionHitResult, const bool, bInRange);

	UPROPERTY(BlueprintAssignable)
	FSelectionCompleteDelegate OnSelectionCompleted;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FCurrentCharacterChange, ARPG01_Character_Base*, NewCharacter, ARPG01_Character_Base*, PreviousCharacter);

	UPROPERTY(BlueprintAssignable)
	FCurrentCharacterChange OnSelectedCharacterChanged;

private:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_PlayerController> PlayerController;

	UPROPERTY(Transient)
	TObjectPtr<AActor> CurrentHighlightedActor;

	UPROPERTY(Transient)
	TObjectPtr<ADecalActor> RangeVisualizationActor;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> CurrentSelectedPlayerCharacter;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_PathPreviewActor> PathPreviewActor;

	FHitResult SelectionHitResult;
	FHitResult HoverHitResult;
	FHitResult GroundHitResult;

	ERPG01_SelectionState CurrentSelectionState = ERPG01_SelectionState::Default;
	float CurrentSelectionRange = -1.f;
	bool bCheckAttitude = false;
	ETeamAttitude::Type TargetAttitude = ETeamAttitude::Friendly;
};
