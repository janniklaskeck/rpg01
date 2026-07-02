// Copyright (c) 2026, Jan-Niklas Keck


#include "Core/RPG01_CharacterManagerComponent.h"

#include "Character/RPG01_Character_Base.h"
#include "Util/RPG01_GameplayStatics.h"

URPG01_CharacterManagerComponent::URPG01_CharacterManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void URPG01_CharacterManagerComponent::RegisterCharacter(ARPG01_Character_Base* Character)
{
	if (!IsValid(Character) || !ensure(!AllCharacters.Contains(Character)))
	{
		return;
	}

	AllCharacters.Add(Character);

	Character->OnDestroyed.AddDynamic(this, &URPG01_CharacterManagerComponent::OnCharacterDestroyed);

	const ERPG01_Faction Faction = static_cast<ERPG01_Faction>(Character->GetGenericTeamId().GetId());

	TArray<ARPG01_Character_Base*>& FactionCharacterArray = FactionCharacterMap.FindOrAdd(Faction);
	FactionCharacterArray.Add(Character);

	TArray<ARPG01_Character_Base*>& GroupCharacterArray = GroupCharacterMap.FindOrAdd(Character->GetGroupID());
	GroupCharacterArray.Add(Character);
}

const TArray<ARPG01_Character_Base*>& URPG01_CharacterManagerComponent::GetAllCharactersOfFaction(const ERPG01_Faction Faction) const
{
	static TArray<ARPG01_Character_Base*> EmptyArray;

	const TArray<ARPG01_Character_Base*>* CharacterArrayPtr = FactionCharacterMap.Find(Faction);
	if (CharacterArrayPtr)
	{
		return *CharacterArrayPtr;
	}

	return EmptyArray;
}

const TArray<ARPG01_Character_Base*>& URPG01_CharacterManagerComponent::GetAllCharactersOfGroup(const int32 GroupID) const
{
	static TArray<ARPG01_Character_Base*> EmptyArray;

	const TArray<ARPG01_Character_Base*>* CharacterArrayPtr = GroupCharacterMap.Find(GroupID);
	if (CharacterArrayPtr)
	{
		return *CharacterArrayPtr;
	}

	return EmptyArray;
}

const TArray<ARPG01_Character_Base*>& URPG01_CharacterManagerComponent::GetAllCharacters() const
{
	return AllCharacters;
}

const TArray<ARPG01_Character_Base*>& URPG01_CharacterManagerComponent::GetPlayerPartyCharacters() const
{
	return GetAllCharactersOfFaction(ERPG01_Faction::PlayerGroup);
}

TArray<ARPG01_Character_Base*> URPG01_CharacterManagerComponent::GetCharactersAroundCharacter(ARPG01_Character_Base* CenterCharacter, const float Radius) const
{
	if (!CenterCharacter || !ensure(Radius > 0))
	{
		return {};
	}

	const FVector CenterCharacterLocation = CenterCharacter->GetActorLocation();

	UE_VLOG_WIRESPHERE(CenterCharacter, LogTemp, Warning, CenterCharacterLocation, Radius, FColor::Yellow, TEXT("Checking for nearby Characters..."));

	TArray<ARPG01_Character_Base*> CharactersInRadius;
	for (ARPG01_Character_Base* Character : AllCharacters)
	{
		const float DistanceSquared = FVector::DistSquared(CenterCharacterLocation, Character->GetActorLocation());
		if (DistanceSquared < FMath::Square(Radius))
		{
			CharactersInRadius.Add(Character);
		}
	}

	return CharactersInRadius;
}

void URPG01_CharacterManagerComponent::OnCharacterDestroyed(AActor* DestroyedActor)
{
	ARPG01_Character_Base* DestroyedCharacter = Cast<ARPG01_Character_Base>(DestroyedActor);

	AllCharacters.Remove(DestroyedCharacter);

	const ERPG01_Faction Faction = DestroyedCharacter->GetFaction();
	FactionCharacterMap[Faction].Remove(DestroyedCharacter);

	GroupCharacterMap[DestroyedCharacter->GetGroupID()].Remove(DestroyedCharacter);
}
