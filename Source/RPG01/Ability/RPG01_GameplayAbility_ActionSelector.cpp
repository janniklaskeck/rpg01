// Copyright (c) 2026, Jan-Niklas Keck


#include "Ability/RPG01_GameplayAbility_ActionSelector.h"

#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterFormationComponent.h"
#include "Core/RPG01_CharacterManagerComponent.h"
#include "Core/Subsystem/RPG01_SelectionSubsystem.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_GameplayStatics.h"

#include "AbilitySystemBlueprintLibrary.h"

bool URPG01_GameplayAbility_ActionSelector::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayTagContainer* SourceTags, 
	const FGameplayTagContainer* TargetTags, 
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

bool URPG01_GameplayAbility_ActionSelector::ShouldAbilityRespondToEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* Payload) const
{
	if (!Super::ShouldAbilityRespondToEvent(ActorInfo, Payload))
	{
		return false;
	}

	if (!Payload || Payload->TargetData.Num() == 0)
	{
		return false;
	}

	return true;
}

void URPG01_GameplayAbility_ActionSelector::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!ensure(TriggerEventData))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	const FHitResult* TargetHitResultPtr = TriggerEventData->TargetData.Get(0)->GetHitResult();
	if (!ensure(TargetHitResultPtr))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	AActor* TargetedActor = TargetHitResultPtr->GetActor();
	if (TargetedActor)
	{
		// Interact:
		// Enemies: WeaponAttack or Move+WeaponAttack
		// Friendlies: Move+Talk
		// Interactable(Item, Door, etc): Move+Interact
		
		// Activate stride and tell it to interact with the target object
		SendGameplayEvent(RPG01::EVENT::Ability_Stride_Interact, *TriggerEventData);
	}
	else
	{
		// Try movement
		SendGameplayEvent(RPG01::EVENT::Ability_Stride, *TriggerEventData);
	}

	/*ARPG01_Character_Base* OwnerCharacter = GetOwnerCharacter();
	if (OwnerCharacter->IsPlayerCharacter() && OwnerCharacter->IsActorSelected())
	{
		URPG01_CharacterManagerComponent* CharacterManagerComponent = URPG01_GameplayStatics::GetCharacterManagerComponent(this);
		const TArray<ARPG01_Character_Base*>& PlayerCharacters = CharacterManagerComponent->GetPlayerPartyCharacters();

		URPG01_CharacterFormationComponent* FormationComponent = OwnerCharacter->GetFormationComponent();
		const TArray<FVector>& FormationLocations = FormationComponent->GetFormationLocations();

		if (!FormationLocations.IsEmpty())
		{
			int32 Index = 0;
			for (ARPG01_Character_Base* Character : PlayerCharacters)
			{
				if (Character == OwnerCharacter)
				{
					continue;
				}

				FHitResult TargetLocationHitResult;
				TargetLocationHitResult.bBlockingHit = true;
				TargetLocationHitResult.ImpactPoint = FormationLocations[Index++];

				FGameplayEventData Payload;
				Payload.TargetData.Add(new FGameplayAbilityTargetData_SingleTargetHit(TargetLocationHitResult));
				UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Ability_Stride_Group, Payload);
			}
		}
	}*/


	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
