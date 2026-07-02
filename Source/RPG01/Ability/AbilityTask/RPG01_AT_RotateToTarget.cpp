// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/AbilityTask/RPG01_AT_RotateToTarget.h"

#include "Character/RPG01_Character_Base.h"

URPG01_AT_RotateToTarget::URPG01_AT_RotateToTarget()
{
	bTickingTask = true;
}

URPG01_AT_RotateToTarget* URPG01_AT_RotateToTarget::RotateTowardsTarget(UGameplayAbility* OwningAbility, FName TaskInstanceName, ARPG01_Character_Base* TargetCharacter, const float Duration /*= 1.f*/)
{
	URPG01_AT_RotateToTarget* NewTask = NewAbilityTask<URPG01_AT_RotateToTarget>(OwningAbility, TaskInstanceName);
	NewTask->TargetCharacter = TargetCharacter;
	NewTask->Duration = Duration;
	return NewTask;
}

void URPG01_AT_RotateToTarget::Activate()
{
	AActor* OwnerActor = GetOwnerActor();
	if (!IsValid(TargetCharacter) || TargetCharacter == OwnerActor || Duration <= 0.f)
	{
		EndTask();
		return;
	}

	RotationToTarget = (TargetCharacter->GetActorLocation() - OwnerActor->GetActorLocation()).GetSafeNormal2D().Rotation();
	RotationToOwner = (OwnerActor->GetActorLocation() - TargetCharacter->GetActorLocation()).GetSafeNormal2D().Rotation();

	InterpolationSpeedOwner = (OwnerActor->GetActorRotation() - RotationToTarget).GetNormalized().Yaw / Duration;
	InterpolationSpeedTarget = (TargetCharacter->GetActorRotation() - RotationToOwner).GetNormalized().Yaw / Duration;
}

void URPG01_AT_RotateToTarget::TickTask(float DeltaTime)
{
	if (Timer >= Duration)
	{
		EndTask();
		return;
	}

	Timer += DeltaTime;

	AActor* OwnerActor = GetOwnerActor();
	{
		const FRotator NewRotation = FMath::RInterpConstantTo(OwnerActor->GetActorRotation(), RotationToTarget, DeltaTime, InterpolationSpeedOwner);
		OwnerActor->SetActorRotation(NewRotation);
	}

	{
		const FRotator NewRotation = FMath::RInterpConstantTo(TargetCharacter->GetActorRotation(), RotationToOwner, DeltaTime, InterpolationSpeedTarget);
		TargetCharacter->SetActorRotation(NewRotation);
	}
}
