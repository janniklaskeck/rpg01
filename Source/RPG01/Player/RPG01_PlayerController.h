// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RPG01_PlayerController.generated.h"

class UInputMappingContext;
class UNiagaraSystem;
struct FInputActionValue;
class UInputAction;
class ARPG01_PlayerPawn;
class URPG01_SelectionComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  Player controller for a top-down perspective game.
 *  Implements point and click based controls
 */
UCLASS(abstract)
class ARPG01_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	ARPG01_PlayerController();

	virtual void SetupInputComponent() override;

	virtual void OnPossess(APawn* InPawn);

	virtual void AcknowledgePossession(APawn* Pawn) override;

	virtual bool SetPause(bool bPause, FCanUnpause CanUnpauseDelegate = FCanUnpause()) override;

public:

	float GetCameraHeight() const;
	float GetCameraYaw() const;

	UFUNCTION(BlueprintCallable)
	bool ActivateSelectedCharacterCharacterAction(URPG01_CharacterActionDataAsset* ActionData);

protected:

	void MoveCamera(const FInputActionValue& Value);

	void ZoomCamera(const FInputActionValue& Value);

	void RotateCamera(const FInputActionValue& Value);

	void ResetCamera(const FInputActionValue& Value);

	void Input_Confirm_Pressed(const FInputActionValue& Value);
	void Input_Confirm_Released(const FInputActionValue& Value);

	void Input_Cancel_Pressed(const FInputActionValue& Value);
	void Input_Cancel_Released(const FInputActionValue& Value);

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGamePausedEvent, bool, bIsPaused);

	UPROPERTY(BlueprintAssignable)
	FGamePausedEvent OnGamePaused;

protected:

	/** Spawns the positive cursor effect */
	UFUNCTION(BlueprintImplementableEvent, Category = "Cursor", meta = (DisplayName = "Cursor Feedback"))
	void BP_CursorFeedback(FVector Location, bool bPositive);

protected:

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputMappingContext> MouseMappingContext;

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputAction> MoveCameraAction;

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputAction> ZoomCameraAction;

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputAction> RotateCameraAction;

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputAction> ResetCameraAction;

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputAction> ConfirmAction;

	UPROPERTY(EditAnywhere, Category = "RPG01|Input")
	TObjectPtr<UInputAction> CancelAction;

protected:

	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = 1.f, ClampMax = 3600.f))
	float RotationSpeed = 90.f;

	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = 0, ClampMax = 10000))
	float MinZoomLevel = 1000.0f;

	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = 0, ClampMax = 10000))
	float MaxZoomLevel = 2500.0f;

	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = 1, ClampMax = 10000))
	float ZoomScaling = 100.0f;

protected:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_PlayerPawn> ControlledPawn;

	float CameraZoom = 0.f;

	float DefaultZoom = 0.f;
};


