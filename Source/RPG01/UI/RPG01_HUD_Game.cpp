// Copyright (c), 2026, Jan-Niklas Keck


#include "UI/RPG01_HUD_Game.h"

#include "Player/RPG01_PlayerController.h"
#include "RPG01_Widget_GameHUD.h"

void ARPG01_HUD_Game::BeginPlay()
{
	Super::BeginPlay();

	GameHUDWidget = CreateWidget<URPG01_Widget_GameHUD>(GetOwningPlayerController(), GameHUDWidgetClass);
	if (ensure(GameHUDWidget))
	{
		GameHUDWidget->AddToViewport(0);
	}
}

URPG01_Widget_GameHUD* ARPG01_HUD_Game::GetGameHUDWidget() const
{
	return GameHUDWidget;
}
