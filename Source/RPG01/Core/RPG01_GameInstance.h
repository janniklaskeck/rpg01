// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "RPG01_GameInstance.generated.h"

UCLASS()
class RPG01_API URPG01_GameInstance : public UGameInstance
{
	GENERATED_BODY()
public:

	virtual void Init() override;
};
