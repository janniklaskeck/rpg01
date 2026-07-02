// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "RPG01_AbilitySystemComponent.generated.h"

class URPG01_GameplayAbility_CharacterAction;
class URPG01_CharacterActionDataAsset;


UCLASS()
class RPG01_API URPG01_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure)
	bool IsCharacterActionActive(URPG01_CharacterActionDataAsset* CharacterActionData) const;

	UFUNCTION(BlueprintPure)
	int32 GetRemainingActionCount() const;

	UFUNCTION(BlueprintPure)
	int32 GetRemainingReactionCount() const;

	UFUNCTION(BlueprintPure)
	int32 GetHealth() const;

	UFUNCTION(BlueprintPure)
	bool IsAlive() const;

protected:

	virtual void NotifyAbilityActivated(const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability) override;

	virtual void NotifyAbilityEnded(FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, bool bWasCancelled) override;

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCharacterActionEvent, URPG01_GameplayAbility_CharacterAction*, ActionAbility);

	UPROPERTY(BlueprintAssignable)
	FCharacterActionEvent OnCharacterActionActivated;

	UPROPERTY(BlueprintAssignable)
	FCharacterActionEvent OnCharacterActionEnded;
};
