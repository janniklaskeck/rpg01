// Copyright (c) 2026, Jan-Niklas Keck


#include "Character/RPG01_CharacterFormationComponent.h"

#include "RPG01_Character_Base.h"

#include "Kismet/KismetSystemLibrary.h"
#include "KismetTraceUtils.h"
#include "NavigationSystem.h"

static TAutoConsoleVariable<bool> CVarShowFormationDebug(TEXT("rpg01.Debug.CharacterFormation"), false, TEXT("Shows character formation debug rendering"), ECVF_Cheat);

URPG01_CharacterFormationComponent::URPG01_CharacterFormationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	constexpr int32 PartySize = 4;
	FormationLocationsCache.SetNumZeroed(PartySize - 1);
}

void URPG01_CharacterFormationComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = GetOwner<ARPG01_Character_Base>();

	OwnerCharacter->OnEncounterStartedEvent.AddDynamic(this, &URPG01_CharacterFormationComponent::OnEncounterStarted);
	OwnerCharacter->OnEncounterEndedEvent.AddDynamic(this, &URPG01_CharacterFormationComponent::OnEncounterEnded);
}

void URPG01_CharacterFormationComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (FormationLeaderComponent != this && ensure(FormationIndex >= 0))
	{
		ARPG01_Character_Base* LeaderCharacter = FormationLeaderComponent->GetOwner<ARPG01_Character_Base>();
		if (LeaderCharacter->GetVelocity().SquaredLength() > 100.f)
		{
			const FVector FormationLocation = FormationLeaderComponent->GetFormationLocations()[FormationIndex];

			AAIController* OwnerAIController = OwnerCharacter->GetController<AAIController>();
			OwnerAIController->MoveToLocation(FormationLocation, 10.f);
		}
	}
	else
	{
		UpdateFormationLocations();
	}
}

void URPG01_CharacterFormationComponent::SetFormationLeader(URPG01_CharacterFormationComponent* NewFormationLeader, const int32 NewFormationIndex)
{
	FormationLeaderComponent = NewFormationLeader;
	FormationIndex = NewFormationIndex;

	if (!OwnerCharacter->IsInEncounter())
	{
		SetComponentTickEnabled(IsValid(NewFormationLeader));
	}
}

TArray<FVector> URPG01_CharacterFormationComponent::GetFormationLocations() const
{
	return FormationLocationsCache;
}

void URPG01_CharacterFormationComponent::UpdateFormationLocations()
{
	const FVector OwnerLocation = OwnerCharacter->GetActorLocation();
	const FVector OwnerForward = OwnerCharacter->GetActorForwardVector();

	const FVector SideOffsetVector = OwnerForward * SideLocationDistance;

	const FVector RightSideOffsetVector = SideOffsetVector.RotateAngleAxis(90.f + SideLocationAngle, FVector::UpVector);
	const FVector RightSideLocation = OwnerLocation + RightSideOffsetVector;
	FVector ValidRightSideLocation;
	const bool bIsRightSideLocationValid = GetValidFormationLocation(RightSideLocation, ValidRightSideLocation);
	if (bIsRightSideLocationValid)
	{
		FormationLocationsCache[0] = ValidRightSideLocation;
	}

	const FVector LeftSideOffsetVector = SideOffsetVector.RotateAngleAxis(-90.f - SideLocationAngle, FVector::UpVector);
	const FVector LeftSideLocation = OwnerLocation + LeftSideOffsetVector;
	FVector ValidLeftSideLocation;
	const bool bIsLeftSideLocationValid = GetValidFormationLocation(LeftSideLocation, ValidLeftSideLocation);
	if (bIsLeftSideLocationValid)
	{
		FormationLocationsCache[1] = ValidLeftSideLocation;
	}

	const FVector BackOffsetVector = OwnerForward * -BackLocationDistance;
	const FVector BackLocation = OwnerLocation + BackOffsetVector;
	FVector ValidBackLocation;
	const bool bIsBackLocationValid = GetValidFormationLocation(BackLocation, ValidBackLocation);
	if (bIsBackLocationValid)
	{
		FormationLocationsCache[2] = ValidBackLocation;
	}

#if WITH_EDITOR
	if (CVarShowFormationDebug.GetValueOnGameThread())
	{
		const FColor ValidColor = FColor::Green;
		const FColor InvalidColor = FColor::Red;
		constexpr float DebugRadius = 10.f;

		DrawDebugSphere(GetWorld(), bIsRightSideLocationValid ? ValidRightSideLocation : RightSideLocation, DebugRadius, 12, bIsRightSideLocationValid ? ValidColor : InvalidColor);
		DrawDebugSphere(GetWorld(), bIsLeftSideLocationValid ? ValidLeftSideLocation : LeftSideLocation, DebugRadius, 12, bIsLeftSideLocationValid ? ValidColor : InvalidColor);
		DrawDebugSphere(GetWorld(), bIsBackLocationValid ? ValidBackLocation : BackLocation, DebugRadius, 12, bIsBackLocationValid ? ValidColor : InvalidColor);
	}
#endif
}

bool URPG01_CharacterFormationComponent::GetValidFormationLocation(const FVector DesiredLocation, FVector& OutValidLocation) const
{
	const FVector OwnerLocation = OwnerCharacter->GetActorLocation();

	UWorld* World = GetWorld();

	FHitResult HitResult;
	const FVector SweepStart = OwnerLocation;
	const FVector SweepEnd = DesiredLocation;
	const FCollisionShape Shape = FCollisionShape::MakeSphere(OwnerCharacter->GetNavAgentPropertiesRef().AgentRadius);
	const FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(URPG01_CharacterFormationComponent_GetValidFormationLocation), false, OwnerCharacter);

	const bool bHit = World->SweepSingleByChannel(HitResult, SweepStart, SweepEnd, FQuat::Identity, ECC_WorldStatic, Shape, QueryParams);

#if WITH_EDITOR
	if (CVarShowFormationDebug.GetValueOnGameThread())
	{
		DrawDebugSphereTraceSingle(World, SweepStart, SweepEnd, Shape.GetSphereRadius(), EDrawDebugTrace::ForOneFrame, bHit, HitResult, FLinearColor::Green, FLinearColor::Red, -1.f);
	}
#endif

	if (bHit)
	{
		UNavigationSystemV1::K2_ProjectPointToNavigation(World, HitResult.Location, OutValidLocation, nullptr, {});
		return false;
	}

	UNavigationSystemV1::K2_ProjectPointToNavigation(World, DesiredLocation, OutValidLocation, nullptr, {});
	return true;
}

void URPG01_CharacterFormationComponent::OnEncounterStarted()
{
	SetComponentTickEnabled(false);
}

void URPG01_CharacterFormationComponent::OnEncounterEnded()
{
	SetComponentTickEnabled(IsValid(FormationLeaderComponent));
}
