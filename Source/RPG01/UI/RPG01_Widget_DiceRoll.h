// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPG01_Widget_DiceRoll.generated.h"

struct FRPG01_DiceRollModifiers;

UCLASS()
class RPG01_API URPG01_Widget_DiceRoll : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintImplementableEvent)
	void ShowDiceRoll(const FRPG01_DiceRollParams& Params);

};
