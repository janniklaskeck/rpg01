// Copyright (c) 2026, Jan-Niklas Keck


#include "Core/RPG01_EncounterComponent.h"

#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "RPG01_CharacterManagerComponent.h"
#include "Subsystem/RPG01_DiceRollSubsystem.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_GameplayStatics.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/PawnMovementComponent.h"
#include "AI/RPG01_AIController.h"

URPG01_EncounterComponent::URPG01_EncounterComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void URPG01_EncounterComponent::StartEncounter(const TArray<ARPG01_Character_Base*>& InitialRelevantCharacters)
{
	if (IsEncounterActive())
	{
		return;
	}

	if (!ensure(!InitialRelevantCharacters.IsEmpty()))
	{
		return;
	}

	UE_VLOG(this, LogTemp, Warning, TEXT("EncounterComponent::StartEncounter"));

	URPG01_CharacterManagerComponent* CharacterManagerComponent = URPG01_GameplayStatics::GetCharacterManagerComponent(this);

	for (ARPG01_Character_Base* Character : InitialRelevantCharacters)
	{
		AddCharacter(Character, false);

		// Add all characters of the same group, ie. from the same pre-built encounter
		const TArray<ARPG01_Character_Base*>& GroupCharacters = CharacterManagerComponent->GetAllCharactersOfGroup(Character->GetGroupID());
		AddCharacters(GroupCharacters, false);

		// Add all characters that are currently perceived since they're most likely relevant to this encounter
		TArray<ARPG01_Character_Base*> PerceivedCharacters = Character->GetController<ARPG01_AIController>()->GetPerceivedCharacters();
		AddCharacters(PerceivedCharacters, false);
	}

	const TArray<ARPG01_Character_Base*>& PlayerCharacters = CharacterManagerComponent->GetPlayerPartyCharacters(); // Always add all player characters
	AddCharacters(PlayerCharacters, false);

	URPG01_DiceRollSubsystem* DiceRollSubsystem = URPG01_GameplayStatics::GetDiceRollSubsystem(this);

	for (ARPG01_Character_Base* Character : EncounterCharacters)
	{
		const int32 Initiative = DiceRollSubsystem->RollInitiative(Character);
		Character->GetCharacterSheetComponent()->SetInitiative(Initiative);
	}

	SortEncounterCharacters();

	bEncounterActive = true;
	OnEncounterStarted.Broadcast();

	for (ARPG01_Character_Base* Character : EncounterCharacters)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Encounter_Start, FGameplayEventData());
	}

	StartTurn();
}

void URPG01_EncounterComponent::EndEncounter()
{
	UE_VLOG(this, LogTemp, Warning, TEXT("EncounterComponent::EndEncounter"));

	EncounterCharacters.Empty();

	bEncounterActive = false;
	OnEncounterEnded.Broadcast();

	for (ARPG01_Character_Base* Character : EncounterCharacters)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Encounter_End, FGameplayEventData());
	}
}

void URPG01_EncounterComponent::StartTurn()
{
	if (!ensure(EncounterCharacters.Num() > 1))
	{
		return;
	}

	ARPG01_Character_Base* Character = EncounterCharacters[0];

	UE_VLOG(this, LogTemp, Warning, TEXT("EncounterComponent::StartTurn: '%s'"), *Character->GetName());

	OnTurnStarted.Broadcast(Character);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Encounter_Turn_Start, FGameplayEventData());
}

void URPG01_EncounterComponent::EndTurn()
{
	if (!ensure(EncounterCharacters.Num() > 1))
	{
		return;
	}

	ARPG01_Character_Base* Character = EncounterCharacters[0];

	UE_VLOG(this, LogTemp, Warning, TEXT("EncounterComponent::EndTurn: '%s'"), *Character->GetName());

	// Swap current character to the end
	for (int32 Index = 1; Index < EncounterCharacters.Num(); Index++)
	{
		EncounterCharacters.Swap(Index - 1, Index);
	}

	OnTurnEnded.Broadcast(Character);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Encounter_Turn_End, FGameplayEventData());

	StartTurn();
}

bool URPG01_EncounterComponent::IsEncounterActive() const
{
	return bEncounterActive;
}

void URPG01_EncounterComponent::AddCharacter(ARPG01_Character_Base* Character, const bool bSortEncounterCharacters)
{
	if (EncounterCharacters.Contains(Character))
	{
		return;
	}
	
	EncounterCharacters.Add(Character);

	if (bSortEncounterCharacters)
	{
		SortEncounterCharacters();
	}

	OnCharacterAdded.Broadcast(Character);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Encounter_Character_Added, FGameplayEventData());
}

void URPG01_EncounterComponent::AddCharacters(const TArray<ARPG01_Character_Base*> Characters, const bool bSortEncounterCharacters)
{
	for (ARPG01_Character_Base* Character : Characters)
	{
		AddCharacter(Character, false);
	}

	if (bSortEncounterCharacters)
	{
		SortEncounterCharacters();
	}
}

void URPG01_EncounterComponent::RemoveCharacter(ARPG01_Character_Base* Character)
{
	if (!EncounterCharacters.Contains(Character))
	{
		return;
	}

	EncounterCharacters.Remove(Character);
	OnCharacterRemoved.Broadcast(Character);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Character, RPG01::EVENT::Encounter_Character_Removed, FGameplayEventData());
}

ARPG01_Character_Base* URPG01_EncounterComponent::GetActiveCharacter() const
{
	if (EncounterCharacters.IsEmpty())
	{
		return nullptr;
	}

	return EncounterCharacters[0];
}

bool URPG01_EncounterComponent::IsCharactersTurn(ARPG01_Character_Base* Character) const
{
	return GetActiveCharacter() == Character;
}

void URPG01_EncounterComponent::SortEncounterCharacters()
{
	if (!IsEncounterActive())
	{
		return;
	}

	Algo::StableSort(EncounterCharacters, [](ARPG01_Character_Base* First, ARPG01_Character_Base* Second)
		{
			URPG01_CharacterSheetComponent* FirstSheet = First->GetCharacterSheetComponent();
			URPG01_CharacterSheetComponent* SecondSheet = Second->GetCharacterSheetComponent();
			const bool bFirstGoesEarlier = FirstSheet->GetInitiative() > SecondSheet->GetInitiative();

			return bFirstGoesEarlier;
		});
}

const TArray<ARPG01_Character_Base*>& URPG01_EncounterComponent::GetEncounterCharacters() const
{
	return EncounterCharacters;
}
