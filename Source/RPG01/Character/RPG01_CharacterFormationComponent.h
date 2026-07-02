// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_CharacterFormationComponent.generated.h"

class ARPG01_Character_Base;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_CharacterFormationComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URPG01_CharacterFormationComponent();

	void BeginPlay() override;

	void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetFormationLeader(URPG01_CharacterFormationComponent* NewFormationLeader, const int32 NewFormationIndex);

public:

	UFUNCTION(BlueprintCallable)
	TArray<FVector> GetFormationLocations() const;

private:

	void UpdateFormationLocations();

	bool GetValidFormationLocation(const FVector DesiredLocation, FVector& OutValidLocation) const;

private:

	UFUNCTION()
	void OnEncounterStarted();

	UFUNCTION()
	void OnEncounterEnded();

private:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	float SideLocationAngle = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	float SideLocationDistance = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	float BackLocationDistance = 100.f;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> OwnerCharacter;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_CharacterFormationComponent> FormationLeaderComponent;

	int32 FormationIndex = -1;

	TArray<FVector> FormationLocationsCache;
};
