// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RPG01_AIBehavior_ProfileDataAsset.generated.h"

class URPG01_AIBehavior_Base;

UCLASS()
class RPG01_API URPG01_AIBehavior_ProfileDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, Instanced)
	TArray<URPG01_AIBehavior_Base*> Behaviors;
};
