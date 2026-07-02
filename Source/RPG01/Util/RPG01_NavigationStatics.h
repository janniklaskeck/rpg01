// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AI/Navigation/NavigationTypes.h"
#include "RPG01_NavigationStatics.generated.h"

class AAIController;

UCLASS()
class RPG01_API URPG01_NavigationStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	static bool FindPath(
		AAIController* AIController,
		FAIMoveRequest& MoveRequest,
		FNavPathSharedPtr& OutNavPathPtr,
		const float MaxLength = -1.f);

	static bool FindPathToTargetLocation(
		AAIController* AIController,
		const FVector& TargetLocation,
		FAIMoveRequest& OutMoveRequest,
		FNavPathSharedPtr& OutNavPathPtr,
		const float MaxLength = -1.f);

	static void LimitPathToLength(
		AAIController* AIController,
		const FAIMoveRequest& MoveRequest,
		const float MaxLength,
		FNavPathSharedPtr& OutNavPathPtr);

private:

	static FVector FindPathLocationWithMaxDistance(const FNavPathSharedPtr& NavPathPtr, const float MaxDistanceAlongPath);

};
