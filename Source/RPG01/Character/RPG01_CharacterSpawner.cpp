// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "RPG01_CharacterSpawner.h"

#include "Util/RPG01_GameplayStatics.h"
#include "RPG01_Character_Base.h"

void ARPG01_CharacterSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (bSpawnOnBeginPlay)
	{
		SpawnCharacters();
	}
}

void ARPG01_CharacterSpawner::SpawnCharacters()
{
	TArray<ARPG01_Character_Base*> SpawnedCharacters;

	for (int32 Index = 0; Index < CharactersToSpawn.Num(); Index++)
	{
		SpawnedCharacters.Add(SpawnCharacter(CharactersToSpawn[Index]));
	}

	if (bSpawnsPlayerParty)
	{
		URPG01_GameplayStatics::SelectPlayerCharacter(this, SpawnedCharacters[0]);
	}
}

ARPG01_Character_Base* ARPG01_CharacterSpawner::SpawnCharacter(FRPG01_CharacterSpawnInfo& SpawnInfo)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	FTransform SpawnTransform = GetActorTransform();
	SpawnTransform += SpawnInfo.SpawnTransform;
	SpawnTransform.SetScale3D(FVector::OneVector);

	return World->SpawnActor<ARPG01_Character_Base>(SpawnInfo.CharacterClass, SpawnTransform, SpawnParams);
}
