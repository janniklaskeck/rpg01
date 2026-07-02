// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RPG01_GameMode_Game.generated.h"

class URPG01_EncounterComponent;
class URPG01_CharacterManagerComponent;

UCLASS()
class RPG01_API ARPG01_GameMode_Game : public AGameModeBase
{
	GENERATED_BODY()
public:

	ARPG01_GameMode_Game();

	virtual void StartPlay() override;

	UFUNCTION(BlueprintPure)
	URPG01_EncounterComponent* GetEncounterComponent() const
	{
		return EncounterComponent;
	}

	UFUNCTION(BlueprintPure)
	URPG01_CharacterManagerComponent* GetCharacterManagerComponent() const
	{
		return CharacterManagerComponent;
	}

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_EncounterComponent> EncounterComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterManagerComponent> CharacterManagerComponent;
};
