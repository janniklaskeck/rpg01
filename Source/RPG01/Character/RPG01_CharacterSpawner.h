// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RPG01_CharacterSpawner.generated.h"

class ARPG01_Character_Base;

USTRUCT()
struct FRPG01_CharacterSpawnInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TSubclassOf<ARPG01_Character_Base> CharacterClass;

	UPROPERTY(EditAnywhere)
	FTransform SpawnTransform;
};

UCLASS(Blueprintable)
class ARPG01_CharacterSpawner : public AActor
{
	GENERATED_BODY()
public:

	void BeginPlay() override;

private:

	void SpawnCharacters();

	ARPG01_Character_Base* SpawnCharacter(FRPG01_CharacterSpawnInfo& SpawnInfo);

private:

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	bool bSpawnsPlayerParty = false;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	bool bSpawnOnBeginPlay = true;

	UPROPERTY(EditDefaultsOnly, Category = "RPG01")
	TArray<FRPG01_CharacterSpawnInfo> CharactersToSpawn;
};