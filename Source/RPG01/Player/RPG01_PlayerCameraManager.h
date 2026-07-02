// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "RPG01_PlayerCameraManager.generated.h"

class ARPG01_Character_Base;

UCLASS()
class RPG01_API ARPG01_PlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable)
	void CameraFocusOnCharacter(ARPG01_Character_Base* Character, bool bZoomIn = false);

	UFUNCTION(BlueprintCallable)
	void CameraFollowCharacter(ARPG01_Character_Base* Character);

protected:

	virtual void UpdateViewTargetInternal(FTViewTarget& OutVT, float DeltaTime) override;

private:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	float LocationInterpolationSpeed = 10.f;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	float RotationInterpolationSpeed = 10.f;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> FollowedCharacter;

};
