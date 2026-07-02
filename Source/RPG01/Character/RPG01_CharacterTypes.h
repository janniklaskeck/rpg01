// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "RPG01_CharacterTypes.generated.h"

UENUM(BlueprintType)
enum class ERPG01_Faction : uint8
{
	NoFaction = 0,
	PlayerGroup,
	Neutral,
	Enemy
};
