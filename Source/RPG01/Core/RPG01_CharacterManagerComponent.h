// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_CharacterManagerComponent.generated.h"

class ARPG01_Character_Base;

enum class ERPG01_Faction : uint8;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_CharacterManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URPG01_CharacterManagerComponent();

public:

	void RegisterCharacter(ARPG01_Character_Base* Character);

	UFUNCTION(BlueprintPure)
	const TArray<ARPG01_Character_Base*>& GetAllCharactersOfFaction(const ERPG01_Faction Faction) const;

	UFUNCTION(BlueprintPure)
	const TArray<ARPG01_Character_Base*>& GetAllCharactersOfGroup(const int32 GroupID) const;

	const TArray<ARPG01_Character_Base*>& GetAllCharacters() const;

	UFUNCTION(BlueprintPure)
	const TArray<ARPG01_Character_Base*>& GetPlayerPartyCharacters() const;

	UFUNCTION(BlueprintCallable)
	TArray<ARPG01_Character_Base*> GetCharactersAroundCharacter(ARPG01_Character_Base* Character, const float Radius) const;

private:

	UFUNCTION()
	void OnCharacterDestroyed(AActor* DestroyedActor);

protected:

	// TODO wrap array so UPROPERTY(Transient) can be used for these
	TMap<ERPG01_Faction, TArray<ARPG01_Character_Base*>> FactionCharacterMap;
	TMap<int32, TArray<ARPG01_Character_Base*>> GroupCharacterMap;

	UPROPERTY(Transient)
	TArray<ARPG01_Character_Base*> AllCharacters;

}; 
