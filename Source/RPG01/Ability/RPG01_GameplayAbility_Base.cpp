// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_GameplayAbility_Base.h"

#include "Character/RPG01_Character_Base.h"
#include "AI/RPG01_AIController.h"

URPG01_GameplayAbility_Base::URPG01_GameplayAbility_Base()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

ARPG01_Character_Base* URPG01_GameplayAbility_Base::GetOwnerCharacter() const
{
	if (!CurrentActorInfo)
	{
		return nullptr;
	}

	return Cast<ARPG01_Character_Base>(GetAvatarActorFromActorInfo());
}

bool URPG01_GameplayAbility_Base::IsOwnerControlledByAI() const
{
	ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();
	if (OwnerCharacter && OwnerCharacter->GetFaction() != ERPG01_Faction::PlayerGroup)
	{
		return true;
	}

	return false;
}
