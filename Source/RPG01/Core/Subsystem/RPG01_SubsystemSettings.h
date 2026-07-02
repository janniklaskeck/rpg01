// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "RPG01_SubsystemSettings.generated.h"

class ADecalActor;
class ARPG01_PathPreviewActor;

UCLASS(config=Game, DefaultConfig)
class RPG01_API URPG01_SubsystemSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:

	URPG01_SubsystemSettings();

public:

	UPROPERTY(EditAnywhere, Config, Category = "RPG01")
	TSubclassOf<ARPG01_PathPreviewActor> PathPreviewClass;

	UPROPERTY(EditAnywhere, Config, Category = "Selection")
	TSubclassOf<ADecalActor> RangeVisualizationActorClass;

	UPROPERTY(EditAnywhere, Config, Category = "Selection")
	FLinearColor SelectedColor;

	UPROPERTY(EditAnywhere, Config, Category = "Selection")
	FLinearColor DeselectedColor;
};
