// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "RPG01_GameplayAbility_Base.generated.h"

class ARPG01_Character_Base;

UCLASS()
class RPG01_API URPG01_GameplayAbility_Base : public UGameplayAbility
{
	GENERATED_BODY()
public:

	URPG01_GameplayAbility_Base();

protected:

	UFUNCTION(BlueprintPure)
	ARPG01_Character_Base* GetOwnerCharacter() const;

	UFUNCTION(BlueprintPure)
	bool IsOwnerControlledByAI() const;

};
