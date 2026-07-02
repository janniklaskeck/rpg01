// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/AbilityTask/RPG01_AT_DiceRoll.h"

#include "Core/Subsystem/RPG01_DiceRollSubsystem.h"
#include "Util/RPG01_GameplayStatics.h"

void URPG01_AT_DiceRoll::OnDiceRollCallback(const FRPG01_DiceRollParams& Result)
{
	OnDiceRollCompleted.Broadcast(Result);
}

URPG01_AT_DiceRoll* URPG01_AT_DiceRoll::RollDice(UGameplayAbility* OwningAbility, FName TaskInstanceName, const FRPG01_DiceRollParams& Params)
{
	URPG01_AT_DiceRoll* NewDiceRollTask = NewAbilityTask<URPG01_AT_DiceRoll>(OwningAbility, TaskInstanceName);
	NewDiceRollTask->Params = Params;
	return NewDiceRollTask;
}

void URPG01_AT_DiceRoll::Activate()
{
	Super::Activate();

	URPG01_DiceRollSubsystem* DiceRollSubsystem = URPG01_GameplayStatics::GetDiceRollSubsystem(this);

	DiceRollSubsystem->OnDiceRollCompleted.AddDynamic(this, &URPG01_AT_DiceRoll::OnDiceRollCallback);

	//DiceRollSubsystem->ShowDiceRoll(Params);
}
