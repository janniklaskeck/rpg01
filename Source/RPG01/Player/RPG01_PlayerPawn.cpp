// Copyright (c), 2026, Jan-Niklas Keck


#include "Player/RPG01_PlayerPawn.h"

#include "Components/SceneComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "../../../../Plugins/Runtime/GameplayAbilities/Source/GameplayAbilities/Public/AbilitySystemComponent.h"


ARPG01_PlayerPawn::ARPG01_PlayerPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	FloatingPawnMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Floating Pawn Movement"));

	FloatingPawnMovement->bConstrainToPlane = true;
	FloatingPawnMovement->SetPlaneConstraintNormal(FVector::UpVector);
	FloatingPawnMovement->SetPlaneConstraintOrigin(FVector::UpVector * 1500.0f);

	ASC = CreateDefaultSubobject<UAbilitySystemComponent>("ASC");
	ASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	ASC->SetIsReplicated(true);
}

UAbilitySystemComponent* ARPG01_PlayerPawn::GetAbilitySystemComponent() const
{
	return ASC;
}
