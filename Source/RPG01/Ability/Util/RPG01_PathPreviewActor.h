// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AITypes.h"
#include "RPG01_PathPreviewActor.generated.h"

class ARPG01_Character_Base;
class USplineComponent;
class UInstancedStaticMeshComponent;

UCLASS()
class RPG01_API ARPG01_PathPreviewActor : public AActor
{
	GENERATED_BODY()
	
public:	
	
	ARPG01_PathPreviewActor();

protected:
	
	virtual void BeginPlay() override;

public:	
	
	virtual void Tick(float DeltaTime) override;

public:

	void Init(ARPG01_Character_Base* SourceCharacter, const float MaxAllowedDistance);

	void SetRemainingDistance(const float RemainingDistance);

	void SetUpdateEnabled(const bool bIsEnabled);

	void UpdatePath();

	float GetPathForDistance(const float MaxDistance, TArray<FVector>& OutPathPoints);

	FNavPathSharedPtr GetNavPathSharedPtr() const;

	const FAIMoveRequest& GetMoveRequest() const;

private:

	void UpdateSpline();

	void UpdateInstancedMeshes();

private:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> SourceCharacter;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	TObjectPtr<USplineComponent> SplineComponent;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	TObjectPtr<UInstancedStaticMeshComponent> PathInstancedStaticMeshComponent;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	FVector InstancedMeshScale = FVector::OneVector;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	TArray<FLinearColor> PreviewColorIntervals;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	float InstanceMeshInterval = 100.f;

	float MaxAllowedDistance = 0.f;
	float RemainingDistance = 0.f;

	bool bUpdatePath = true;

	FAIMoveRequest MoveRequest;
	FNavPathSharedPtr NavPathPtr;
};
