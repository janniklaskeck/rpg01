// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "RPG01_AT_WaitCustomInput.generated.h"

class UInputAction;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInputPressDelegate, float, TimeWaited);


UCLASS()
class RPG01_API URPG01_AT_WaitCustomInput : public UAbilityTask
{
	GENERATED_BODY()

public:
	//UFUNCTION()
	//void OnPressCallback();
	//
	//virtual void Activate() override;

protected:

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> CustomInputAction;

	float StartTime = 0.f;
	bool bTestInitialState = false;
	uint32 InputBindingHandle = 0;
	FDelegateHandle DelegateHandle;
	EAbilityGenericReplicatedEvent::Type ReplicationEvent = EAbilityGenericReplicatedEvent::Type::GenericConfirm;
};

UCLASS()
class RPG01_API URPG01_AT_WaitCustomInputRelease : public URPG01_AT_WaitCustomInput
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintAssignable)
	FInputPressDelegate OnRelease;

	UFUNCTION()
	void OnReleaseCallback();

	virtual void Activate() override;

	/** Wait until the user presses the input button for this ability's activation. Returns time this node spent waiting for the press. Will return 0 if input was already down. */
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static URPG01_AT_WaitCustomInputRelease* WaitCustomInputRelease(
		UGameplayAbility* OwningAbility,
		UInputAction* InCustomInputAction,
		EAbilityGenericReplicatedEvent::Type ReplicationEvent = EAbilityGenericReplicatedEvent::Type::GenericConfirm,
		bool bTestAlreadyPressed = false);



};