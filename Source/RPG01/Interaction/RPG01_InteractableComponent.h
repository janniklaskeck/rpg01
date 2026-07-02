// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_InteractableComponent.generated.h"

class UMeshComponent;
class UMaterialInterface;

/**
 * Component that handles being interacted with.
 * Selection, Highlight, pickup, attack etc
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_InteractableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	URPG01_InteractableComponent();

protected:

	virtual void BeginPlay() override;

public:	

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	void SetHighlightMeshComponent(UMeshComponent* MeshComponent);
	
	void SetHighlightEnabled(const bool bEnabled);

	void SetSelectionEnabled(const bool bEnabled);

	bool IsActorSelected() const;

	bool IsActorHighlighted() const;

private:

	void UpdateState();

private:

	UPROPERTY(EditDefaultsOnly, Category = "Materials")
	TObjectPtr<UMaterialInterface> OutlineMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Materials")
	FColor EnemyColor = FColor::Red;

	UPROPERTY(EditDefaultsOnly, Category = "Materials")
	FColor FriendlyColor = FColor::Green;

	UPROPERTY(EditDefaultsOnly, Category = "Materials")
	FColor NeutralColor = FColor::Yellow;

	UPROPERTY(EditDefaultsOnly, Category = "Materials")
	float SelectionPulseSpeedMultiplier = 1.f;

private:

	bool bHighlightEnabled = false;
	bool bIsSelected = false;

	UPROPERTY(Transient)
	TObjectPtr<UMeshComponent> HighlightMeshComponent;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> HighlightMaterialInstance;
};
