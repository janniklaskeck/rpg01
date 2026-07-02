// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_AbilitySystemComponent.h"

#include "RPG01_GameplayAbility_CharacterAction.h"
#include "RPG01_CharacterActionDataAsset.h"
#include "Character/RPG01_CharacterAttributeSet.h"

void URPG01_AbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool URPG01_AbilitySystemComponent::IsCharacterActionActive(URPG01_CharacterActionDataAsset* CharacterActionData) const
{
	FGameplayAbilitySpec* Spec = FindAbilitySpecFromClass(CharacterActionData->GrantedAbility);
	if (!Spec)
	{
		return false;
	}

	return Spec->IsActive();
}

int32 URPG01_AbilitySystemComponent::GetRemainingActionCount() const
{
	bool bDummy;
	const float RawValue = GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetActionsAttribute(), bDummy);
	return FMath::RoundHalfToZero(RawValue);
}

int32 URPG01_AbilitySystemComponent::GetRemainingReactionCount() const
{
	bool bDummy;
	const float RawValue = GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetReactionsAttribute(), bDummy);
	return FMath::RoundHalfToZero(RawValue);
}

int32 URPG01_AbilitySystemComponent::GetHealth() const
{
	bool bDummy;
	const float RawValue = GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetHPAttribute(), bDummy);
	return FMath::RoundHalfToZero(RawValue);
}

bool URPG01_AbilitySystemComponent::IsAlive() const
{
	return GetHealth() > 0;
}

void URPG01_AbilitySystemComponent::NotifyAbilityActivated(const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability)
{
	Super::NotifyAbilityActivated(Handle, Ability);

	if (URPG01_GameplayAbility_CharacterAction* ActionAbility = Cast<URPG01_GameplayAbility_CharacterAction>(Ability))
	{
		if (IsValid(ActionAbility->GetCharacterActionData()))
		{
			OnCharacterActionActivated.Broadcast(ActionAbility);
		}
	}
}

void URPG01_AbilitySystemComponent::NotifyAbilityEnded(FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, bool bWasCancelled)
{
	Super::NotifyAbilityEnded(Handle, Ability, bWasCancelled);

	if (URPG01_GameplayAbility_CharacterAction* ActionAbility = Cast<URPG01_GameplayAbility_CharacterAction>(Ability))
	{
		if (IsValid(ActionAbility->GetCharacterActionData()))
		{
			OnCharacterActionEnded.Broadcast(ActionAbility);
		}
	}
}
