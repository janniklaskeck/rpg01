// Copyright (c), 2026, Jan-Niklas Keck

#include "RPG01_AIBehavior_Base.h"

#include "AI/RPG01_AIBehaviorComponent.h"
#include "AI/RPG01_AIController.h"

void URPG01_AIBehavior_Base::Init(URPG01_AIBehaviorComponent* InBehaviorComponent)
{
	BehaviorComponent = InBehaviorComponent;

	AIController = BehaviorComponent->GetOwner<ARPG01_AIController>();
}

void URPG01_AIBehavior_Base::CancelBehavior()
{
	OnExecutionFinished(true);
}

void URPG01_AIBehavior_Base::FinishExecute(const bool bWasSuccessful)
{
	OnExecutionFinished(false);
	BehaviorComponent->OnBehaviorFinishedExecution(this);
}
