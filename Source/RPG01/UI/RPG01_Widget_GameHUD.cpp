// Copyright (c) 2026, Jan-Niklas Keck


#include "UI/RPG01_Widget_GameHUD.h"

#include "RPG01_Widget_ActionLog.h"
#include "RPG01_Widget_DiceRoll.h"

URPG01_Widget_DiceRoll* URPG01_Widget_GameHUD::GetDiceRollWidget() const
{
	return DiceRollWidget;
}

URPG01_Widget_ActionLog* URPG01_Widget_GameHUD::GetActionLogWidget() const
{
	return ActionLogWidget;
}
