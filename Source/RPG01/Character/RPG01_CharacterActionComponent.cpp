// Copyright (c) 2026, Jan-Niklas Keck


#include "Character/RPG01_CharacterActionComponent.h"

#include "RPG01_Character_Base.h"
#include "Ability/RPG01_CharacterActionDataAsset.h"

#include "AbilitySystemComponent.h"

URPG01_CharacterActionComponent::URPG01_CharacterActionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

}

void URPG01_CharacterActionComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = GetOwner<ARPG01_Character_Base>();
	ASC = OwnerCharacter->GetAbilitySystemComponent();

}

void URPG01_CharacterActionComponent::SetAbilityData(URPG01_CharacterActionDataAsset* ActionData, const int32 Index)
{
	ActionDataMap.FindOrAdd(Index) = ActionData;

	OnActionDataChanged.Broadcast(Index, ActionData);
}

URPG01_CharacterActionDataAsset* URPG01_CharacterActionComponent::GetActionData(const int32 Index) const
{
	URPG01_CharacterActionDataAsset* const* DataPtr = ActionDataMap.Find(Index);
	if (!DataPtr)
	{
		return nullptr;
	}

	return *DataPtr;
}
