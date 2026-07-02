// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/AbilityTask/RPG01_AT_WaitCustomInput.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputSubsystems.h"

void URPG01_AT_WaitCustomInputRelease::OnReleaseCallback()
{
	const float ElapsedTime = GetWorld()->GetTimeSeconds() - StartTime;

	UAbilitySystemComponent* ASC = AbilitySystemComponent.Get();
	if (!Ability || !ASC)
	{
		return;
	}

	ASC->AbilityReplicatedEventDelegate(ReplicationEvent, GetAbilitySpecHandle(), GetActivationPredictionKey()).Remove(DelegateHandle);

	FScopedPredictionWindow ScopedPrediction(ASC, IsPredictingClient());

	if (IsPredictingClient())
	{
		// Tell the server about this
		ASC->ServerSetReplicatedEvent(ReplicationEvent, GetAbilitySpecHandle(), GetActivationPredictionKey(), ASC->ScopedPredictionKey);
	}
	else
	{
		ASC->ConsumeGenericReplicatedEvent(ReplicationEvent, GetAbilitySpecHandle(), GetActivationPredictionKey());
	}

	// We are done. Kill us so we don't keep getting broadcast messages
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnRelease.Broadcast(ElapsedTime);
	}
	EndTask();
}

URPG01_AT_WaitCustomInputRelease* URPG01_AT_WaitCustomInputRelease::WaitCustomInputRelease(
	class UGameplayAbility* OwningAbility, 
	UInputAction* InCustomInputAction,
	EAbilityGenericReplicatedEvent::Type ReplicationEvent,
	bool bTestAlreadyPressed)
{
	URPG01_AT_WaitCustomInputRelease* Task = NewAbilityTask<URPG01_AT_WaitCustomInputRelease>(OwningAbility);
	Task->bTestInitialState = bTestAlreadyPressed;
	Task->CustomInputAction = InCustomInputAction;
	return Task;
}

void URPG01_AT_WaitCustomInputRelease::Activate()
{
	StartTime = GetWorld()->GetTimeSeconds();

	UAbilitySystemComponent* ASC = AbilitySystemComponent.Get();
	if (!ASC || !Ability || !CustomInputAction)
	{
		EndTask();
		return;
	}

	if (IsLocallyControlled())
	{
		APawn* Pawn = Cast<APawn>(GetAvatarActor());
		if (!Pawn) 
		{
			EndTask();
			return; 
		}

		UEnhancedInputComponent* InputComponent = Cast<UEnhancedInputComponent>(Pawn->InputComponent);
		if (!InputComponent)
		{ 
			EndTask();
			return; 
		}

		if (bTestInitialState)
		{//TODO
			/*APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
			if (PC)
			{
				UEnhancedInputLocalPlayerSubsystem* InputSubsystem = PC->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
				
				if (InputSubsystem && InputSubsystem->GetPlayerInput())
				{
					const FInputActionValue& CurrentActionValue = InputComponent->GetBoundActionValue(CustomInputAction);
					if (CurrentActionValue.)
					{

					}

					for (const FEnhancedActionKeyMapping& Mapping : InputSubsystem->GetPlayerInput()->GetEnhancedActionMappings())
					{
						if (Mapping.Action == CustomInputAction && Pawn->GetController()->WasInputKeyJustReleased(Mapping.Key))
						{
							OnReleaseCallback();
							return;
						}
					}
				}
			}*/
		}

		auto& InputBinding = InputComponent->BindAction(CustomInputAction, ETriggerEvent::Completed, this, &ThisClass::OnReleaseCallback);
		InputBindingHandle = InputBinding.GetHandle();
	}
	else
	{
		DelegateHandle = ASC->AbilityReplicatedEventDelegate(ReplicationEvent, GetAbilitySpecHandle(), GetActivationPredictionKey()).AddUObject(this, &URPG01_AT_WaitCustomInputRelease::OnReleaseCallback);
		if (IsForRemoteClient())
		{
			if (!ASC->CallReplicatedEventDelegateIfSet(ReplicationEvent, GetAbilitySpecHandle(), GetActivationPredictionKey()))
			{
				SetWaitingOnRemotePlayerData();
			}
		}
	}
}
