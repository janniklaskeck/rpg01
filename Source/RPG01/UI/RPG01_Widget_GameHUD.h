// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPG01_Widget_GameHUD.generated.h"

class URPG01_Widget_DiceRoll;
class URPG01_Widget_ActionLog;


UCLASS()
class RPG01_API URPG01_Widget_GameHUD : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintPure)
	URPG01_Widget_DiceRoll* GetDiceRollWidget() const;

	UFUNCTION(BlueprintPure)
	URPG01_Widget_ActionLog* GetActionLogWidget() const;

protected:

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<URPG01_Widget_DiceRoll> DiceRollWidget;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<URPG01_Widget_ActionLog> ActionLogWidget;

};
