// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/Util/RPG01_PathPreviewActor.h"

#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Util/RPG01_GameplayStatics.h"

#include "AIController.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SplineComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "Util/RPG01_NavigationStatics.h"

ARPG01_PathPreviewActor::ARPG01_PathPreviewActor()
{
	PrimaryActorTick.bCanEverTick = true;

	SplineComponent = CreateDefaultSubobject<USplineComponent>("SplineComponent");
	SetRootComponent(SplineComponent);

	PathInstancedStaticMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>("PathInstancedStaticMeshComponent");
	PathInstancedStaticMeshComponent->SetupAttachment(SplineComponent);

	MoveRequest.SetAcceptanceRadius(10.f);
	MoveRequest.SetReachTestIncludesAgentRadius(true);
	MoveRequest.SetAllowPartialPath(true);
	MoveRequest.SetUsePathfinding(true);
	MoveRequest.SetProjectGoalLocation(true);
	MoveRequest.SetRequireNavigableEndLocation(false);
}

void ARPG01_PathPreviewActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void ARPG01_PathPreviewActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(SourceCharacter))
	{
		return;
	}

	if (!FMath::IsNearlyZero(SourceCharacter->GetVelocity().Size()))
	{
		return;
	}

	UpdatePath();
	UpdateSpline();
	UpdateInstancedMeshes();
}

void ARPG01_PathPreviewActor::Init(ARPG01_Character_Base* InSourceCharacter, const float InMaxAllowedDistance)
{
	SourceCharacter = InSourceCharacter;
	MaxAllowedDistance = InMaxAllowedDistance;
}

void ARPG01_PathPreviewActor::SetRemainingDistance(const float InRemainingDistance)
{
	RemainingDistance = FMath::Max(0.f, InRemainingDistance);
}

void ARPG01_PathPreviewActor::SetUpdateEnabled(const bool bIsEnabled)
{
	bUpdatePath = bIsEnabled;
}

void ARPG01_PathPreviewActor::UpdatePath()
{
	if (!bUpdatePath)
	{
		return;
	}

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);

	FHitResult CursorHitResult;
	const bool bHit = PlayerController->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_WorldStatic), false, CursorHitResult);
	if (!bHit)
	{
		return;
	}

	AAIController* AIController = SourceCharacter->GetController<AAIController>();

	const FVector PathEnd = CursorHitResult.ImpactPoint;
	MoveRequest.UpdateGoalLocation(PathEnd);
	MoveRequest.SetNavigationFilter(AIController->GetDefaultNavigationFilterClass());
	MoveRequest.SetCanStrafe(AIController->bAllowStrafe);

	URPG01_NavigationStatics::FindPath(AIController, MoveRequest, NavPathPtr);
}

float ARPG01_PathPreviewActor::GetPathForDistance(const float MaxDistance, TArray<FVector>& OutPathPoints)
{
	UpdatePath();
	UpdateSpline();

	const float ClampedDistance = FMath::Min(MaxDistance, SplineComponent->GetSplineLength());
	const FVector EndLocation = SplineComponent->GetLocationAtDistanceAlongSpline(ClampedDistance, ESplineCoordinateSpace::World);

	for (int32 Index = 0; Index < SplineComponent->GetNumberOfSplinePoints(); Index++)
	{
		const float PointDistance = SplineComponent->GetDistanceAlongSplineAtSplinePoint(Index);
		
		if (FMath::IsNearlyEqual(ClampedDistance, PointDistance) || PointDistance > ClampedDistance)
		{
			OutPathPoints.Add(EndLocation);
			break;
		}
		else
		{
			const FVector& SplinePointLocation = SplineComponent->GetLocationAtSplinePoint(Index, ESplineCoordinateSpace::World);
			OutPathPoints.Add(SplinePointLocation);
		}
	}

	return ClampedDistance;
}

FNavPathSharedPtr ARPG01_PathPreviewActor::GetNavPathSharedPtr() const
{
	return NavPathPtr;
}

const FAIMoveRequest& ARPG01_PathPreviewActor::GetMoveRequest() const
{
	return MoveRequest;
}

void ARPG01_PathPreviewActor::UpdateSpline()
{
	if (!NavPathPtr)
	{
		return;
	}

	TArray<FNavPathPoint> PathPoints = NavPathPtr->GetPathPoints();
	if (PathPoints.IsEmpty())
	{
		return;
	}

	SplineComponent->ClearSplinePoints(false);

	float Length = 0.f;
	for (int32 Index = 0; Index < PathPoints.Num(); Index++)
	{
		const FVector& Point = PathPoints[Index].Location;
		SplineComponent->AddSplinePoint(Point, ESplineCoordinateSpace::World, false);
		SplineComponent->SetTangentAtSplinePoint(Index, FVector::ZeroVector, ESplineCoordinateSpace::World, false);
	}

	SplineComponent->UpdateSpline();
}

void ARPG01_PathPreviewActor::UpdateInstancedMeshes()
{
	if (!NavPathPtr)
	{
		return;
	}

	TArray<FNavPathPoint> PathPoints = NavPathPtr->GetPathPoints();
	if (PathPoints.IsEmpty())
	{
		return;
	}

	int32 ValidPathPointsNecessary = 0;
	float ValidPathDistance = 0.f;

	PathInstancedStaticMeshComponent->ClearInstances();
	PathInstancedStaticMeshComponent->SetNumCustomDataFloats(3);

	if (!PathPoints.IsEmpty())
	{
		const float SplineLength = SplineComponent->GetSplineLength();

		ValidPathDistance = SplineComponent->GetDistanceAlongSplineAtLocation(PathPoints.Last().Location, ESplineCoordinateSpace::World);
		ValidPathPointsNecessary = FMath::RoundHalfToZero(ValidPathDistance / InstanceMeshInterval) + 1;

		const float CharacterSpeed = SourceCharacter->GetCharacterSheetComponent()->GetSpeedInMeters();

		for (int32 Index = 0; Index < ValidPathPointsNecessary; Index++)
		{
			const float DistanceAlongSpline = Index * InstanceMeshInterval;
			FVector ProjectedPoint = SplineComponent->GetLocationAtDistanceAlongSpline(DistanceAlongSpline, ESplineCoordinateSpace::World);
			UNavigationSystemV1::K2_ProjectPointToNavigation(this, ProjectedPoint, ProjectedPoint, nullptr, {});
			FTransform Transform(ProjectedPoint);
			Transform.SetScale3D(InstancedMeshScale);
			const int32 InstanceIndex = PathInstancedStaticMeshComponent->AddInstance(Transform, true);

			TArray<float> IntervalThresholds;			
			for (int32 ColorIndex = 0; ColorIndex < PreviewColorIntervals.Num(); ColorIndex++)
			{
				IntervalThresholds.Add(CharacterSpeed * (ColorIndex + 1));
			}

			if (RemainingDistance > 0.f)
			{
				IntervalThresholds.Insert(RemainingDistance, 0);
				IntervalThresholds.RemoveAt(IntervalThresholds.Num() - 1);
			}

			int32 IntervalIndex = 0;
			for (int32 ColorIndex = 0; ColorIndex < PreviewColorIntervals.Num(); ColorIndex++)
			{
				const float IntervalThreshold = IntervalThresholds[ColorIndex];
				if (DistanceAlongSpline < IntervalThreshold)
				{
					IntervalIndex = ColorIndex;
					break;
				}
			}

			const FLinearColor& IntervalColor = PreviewColorIntervals[IntervalIndex];

			PathInstancedStaticMeshComponent->SetCustomDataValue(InstanceIndex, 0, IntervalColor.R, false);
			PathInstancedStaticMeshComponent->SetCustomDataValue(InstanceIndex, 1, IntervalColor.G, false);
			PathInstancedStaticMeshComponent->SetCustomDataValue(InstanceIndex, 2, IntervalColor.B, false);
		}

		PathInstancedStaticMeshComponent->MarkRenderStateDirty();
	}
}
