// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPG01_Widget3D_Character.generated.h"

class ARPG01_Character_Base;

UCLASS()
class RPG01_API URPG01_Widget3D_Character : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void Init(ARPG01_Character_Base* InOwnerCharacter);

	UFUNCTION(BlueprintImplementableEvent, Category = "RPG01")
	void ShowDiceRoll(const FRPG01_DiceRollParams& Params);

protected:

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ARPG01_Character_Base> OwnerCharacter;

};
