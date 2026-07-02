// Copyright (c), 2026, Jan-Niklas Keck


#include "RPG01_GameMode_Game.h"

#include "RPG01_EncounterComponent.h"
#include "RPG01_CharacterManagerComponent.h"

ARPG01_GameMode_Game::ARPG01_GameMode_Game()
{
	EncounterComponent = CreateDefaultSubobject<URPG01_EncounterComponent>("EncounterComponent");
	CharacterManagerComponent = CreateDefaultSubobject<URPG01_CharacterManagerComponent>("CharacterManagerComponent");

}

void ARPG01_GameMode_Game::StartPlay()
{
	Super::StartPlay();
}
