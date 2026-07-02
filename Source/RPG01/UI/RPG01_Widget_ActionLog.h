// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPG01_Widget_ActionLog.generated.h"


UCLASS()
class RPG01_API URPG01_Widget_ActionLog : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintImplementableEvent)
	void AddEntry(AActor* Source, AActor* Target, const int32 RollResult, const int32 DC);

};
