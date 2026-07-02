// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RPG01_HUD_Game.generated.h"

class URPG01_Widget_GameHUD;

UCLASS()
class RPG01_API ARPG01_HUD_Game : public AHUD
{
	GENERATED_BODY()
	
public:
	
	virtual void BeginPlay() override;

public:

	UFUNCTION(BlueprintPure)
	URPG01_Widget_GameHUD* GetGameHUDWidget() const;

protected:

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<URPG01_Widget_GameHUD> GameHUDWidgetClass;

protected:

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<URPG01_Widget_GameHUD> GameHUDWidget;

};

