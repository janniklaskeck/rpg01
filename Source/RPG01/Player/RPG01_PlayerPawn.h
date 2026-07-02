// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AbilitySystemInterface.h"
#include "RPG01_PlayerPawn.generated.h"

class UCameraComponent;
class UFloatingPawnMovement;

UCLASS()
class RPG01_API ARPG01_PlayerPawn : 
	public APawn,
	public IAbilitySystemInterface
{
	GENERATED_BODY()

public:

	ARPG01_PlayerPawn();

public:

	UAbilitySystemComponent* GetAbilitySystemComponent() const override;

private:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAbilitySystemComponent> ASC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG01|Components", meta = (AllowPrivateAccess = "true"))
	UFloatingPawnMovement* FloatingPawnMovement;

};
