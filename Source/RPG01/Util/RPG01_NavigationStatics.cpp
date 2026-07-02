// Copyright (c) 2026, Jan-Niklas Keck


#include "Util/RPG01_NavigationStatics.h"

#include "AIController.h"
#include "AI/Navigation/NavigationTypes.h"
#include "NavigationData.h"

bool URPG01_NavigationStatics::FindPath(
	AAIController* AIController, 
	FAIMoveRequest& MoveRequest, 
	FNavPathSharedPtr& OutNavPathPtr,
	const float MaxLength)
{
	if (!AIController)
	{
		return false;
	}

	FPathFindingQuery Query;
	AIController->BuildPathfindingQuery(MoveRequest, Query);
	AIController->FindPathForMoveRequest(MoveRequest, Query, OutNavPathPtr);

	if (MaxLength < 0.f || OutNavPathPtr->GetLength() < MaxLength)
	{
		return true;
	}

	const FVector AdjustedTargetLocation = FindPathLocationWithMaxDistance(OutNavPathPtr, MaxLength);

	MoveRequest.UpdateGoalLocation(AdjustedTargetLocation);
	AIController->BuildPathfindingQuery(MoveRequest, Query);
	AIController->FindPathForMoveRequest(MoveRequest, Query, OutNavPathPtr);

	return true;
}

bool URPG01_NavigationStatics::FindPathToTargetLocation(
	AAIController* AIController, 
	const FVector& TargetLocation,
	FAIMoveRequest& OutMoveRequest,
	FNavPathSharedPtr& OutNavPathPtr,
	const float MaxLength)
{
	if (!AIController)
	{
		return false;
	}

	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalLocation(TargetLocation);
	MoveRequest.SetNavigationFilter(AIController->GetDefaultNavigationFilterClass());
	MoveRequest.SetCanStrafe(AIController->bAllowStrafe);
	MoveRequest.SetAcceptanceRadius(10.f);
	MoveRequest.SetReachTestIncludesAgentRadius(true);
	MoveRequest.SetAllowPartialPath(true);
	MoveRequest.SetUsePathfinding(true);
	MoveRequest.SetProjectGoalLocation(true);
	MoveRequest.SetRequireNavigableEndLocation(false);

	FPathFindingQuery Query;
	AIController->BuildPathfindingQuery(MoveRequest, Query);
	AIController->FindPathForMoveRequest(MoveRequest, Query, OutNavPathPtr);

	if (MaxLength < 0.f || !OutNavPathPtr || OutNavPathPtr->GetLength() < MaxLength)
	{
		OutMoveRequest = MoveRequest;
		return true;
	}

	const FVector AdjustedTargetLocation = FindPathLocationWithMaxDistance(OutNavPathPtr, MaxLength);

	MoveRequest.UpdateGoalLocation(AdjustedTargetLocation);
	AIController->BuildPathfindingQuery(MoveRequest, Query);
	AIController->FindPathForMoveRequest(MoveRequest, Query, OutNavPathPtr);

	OutMoveRequest = MoveRequest;
	return true;
}

void URPG01_NavigationStatics::LimitPathToLength(
	AAIController* AIController,
	const FAIMoveRequest& MoveRequest,
	const float MaxLength,
	FNavPathSharedPtr& OutNavPathPtr)
{
	if (!AIController)
	{
		return;
	}

	const FVector AdjustedTargetLocation = FindPathLocationWithMaxDistance(OutNavPathPtr, MaxLength);
	MoveRequest.UpdateGoalLocation(AdjustedTargetLocation);

	FPathFindingQuery Query;
	AIController->BuildPathfindingQuery(MoveRequest, Query);
	AIController->FindPathForMoveRequest(MoveRequest, Query, OutNavPathPtr);
}

FVector URPG01_NavigationStatics::FindPathLocationWithMaxDistance(const FNavPathSharedPtr& NavPathPtr, const float MaxDistanceAlongPath)
{
	if (!NavPathPtr)
	{
		return FVector::ZeroVector;
	}

	TArray<FNavPathPoint> PathPoints = NavPathPtr->GetPathPoints();
	if (PathPoints.IsEmpty())
	{
		return FVector::ZeroVector;
	}

	float TotalDistance = 0.f;

	for (int32 Index = 1; Index < PathPoints.Num(); Index++)
	{
		const FVector& CurrentPoint = PathPoints[Index - 1].Location;
		const FVector& NextPoint = PathPoints[Index].Location;
		const float Distance = FVector::Dist(CurrentPoint, NextPoint);

		const float NewTotalDistance = TotalDistance + Distance;
		if (NewTotalDistance >= MaxDistanceAlongPath)
		{
			const float Delta = FMath::Abs(TotalDistance - MaxDistanceAlongPath);

			return CurrentPoint + (NextPoint - CurrentPoint).GetSafeNormal() * Delta;
		}
		TotalDistance = NewTotalDistance;
	}

	return PathPoints.Last().Location;
}
