// Copyright (c) 2026, Jan-Niklas Keck


#include "Player/RPG01_PlayerCameraManager.h"

#include "RPG01_PlayerController.h"
#include "Character/RPG01_Character_Base.h"

void ARPG01_PlayerCameraManager::CameraFocusOnCharacter(ARPG01_Character_Base* Character, bool bZoomIn /*= false*/)
{
	if (!Character)
	{
		return;
	}

	APawn* ViewTargetPawn = GetViewTargetPawn();
	ViewTargetPawn->SetActorLocation(Character->GetActorLocation());
	
	CameraFollowCharacter(nullptr); // Reset followed character
}

void ARPG01_PlayerCameraManager::CameraFollowCharacter(ARPG01_Character_Base* Character)
{
	// When resetting to non follow mode set the ViewTargetPawn location to the previously followed character so the camera doesn't jump
	APawn* ViewTargetPawn = GetViewTargetPawn();
	if (FollowedCharacter && !Character && ViewTargetPawn)
	{
		ViewTargetPawn->SetActorLocation(FollowedCharacter->GetActorLocation());
	}

	FollowedCharacter = Character;
}

void ARPG01_PlayerCameraManager::UpdateViewTargetInternal(FTViewTarget& OutVT, float DeltaTime)
{
	//Super::UpdateViewTargetInternal(OutVT, DeltaTime);

	ARPG01_PlayerController* Controller = OutVT.Target->GetInstigatorController<ARPG01_PlayerController>();

	FVector ViewTargetLocation;
	if (FollowedCharacter)
	{
		ViewTargetLocation = FollowedCharacter->GetActorLocation();
	}
	else
	{
		ViewTargetLocation = OutVT.Target->GetActorLocation();
	}

	FRotator NewCameraRotation = Controller->GetControlRotation();
	NewCameraRotation.Roll = 0.f;
	NewCameraRotation.Pitch = -45.f;

	const FVector VectorToViewTarget = NewCameraRotation.RotateVector(FVector::ForwardVector);

	const FVector NewCameraLocation = ViewTargetLocation - VectorToViewTarget * Controller->GetCameraHeight();
	
	OutVT.POV.Location = FMath::VInterpTo(GetCameraLocation(), NewCameraLocation, DeltaTime, LocationInterpolationSpeed);
	OutVT.POV.Rotation = FMath::RInterpTo(GetCameraRotation(), NewCameraRotation, DeltaTime, RotationInterpolationSpeed);
}
