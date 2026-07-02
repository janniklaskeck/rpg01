// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_EncounterComponent.generated.h"

class ARPG01_Character_Base;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_EncounterComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URPG01_EncounterComponent();

public:

	void StartEncounter(const TArray<ARPG01_Character_Base*>& InitialRelevantCharacters);

	void EndEncounter();

	void StartTurn();

public:

	UFUNCTION(BlueprintCallable)
	void EndTurn();

	UFUNCTION(BlueprintPure)
	bool IsEncounterActive() const;

public:

	void AddCharacter(ARPG01_Character_Base* InCharacter, const bool bSortEncounterCharacters = true);

	void RemoveCharacter(ARPG01_Character_Base* Character);

public:

	UFUNCTION(BlueprintCallable)
	const TArray<ARPG01_Character_Base*>& GetEncounterCharacters() const;

	UFUNCTION(BlueprintCallable)
	ARPG01_Character_Base* GetActiveCharacter() const;

	UFUNCTION(BlueprintPure)
	bool IsCharactersTurn(ARPG01_Character_Base* Character) const;

private:

	void AddCharacters(const TArray<ARPG01_Character_Base*> Characters, const bool bSortEncounterCharacters);

	void SortEncounterCharacters();

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEncounterEvent);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEncounterCharacterAddedRemoved, ARPG01_Character_Base*, Character);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEncounterTurnEvent, ARPG01_Character_Base*, Character);

	UPROPERTY(BlueprintAssignable)
	FEncounterEvent OnEncounterStarted;

	UPROPERTY(BlueprintAssignable)
	FEncounterEvent OnEncounterEnded;

	UPROPERTY(BlueprintAssignable)
	FEncounterCharacterAddedRemoved OnCharacterAdded;

	UPROPERTY(BlueprintAssignable)
	FEncounterCharacterAddedRemoved OnCharacterRemoved;

	UPROPERTY(BlueprintAssignable)
	FEncounterTurnEvent OnTurnStarted;

	UPROPERTY(BlueprintAssignable)
	FEncounterTurnEvent OnTurnEnded;

protected:

	// Index 0 is current active character
	UPROPERTY(Transient)
	TArray<ARPG01_Character_Base*> EncounterCharacters;

	bool bEncounterActive = false;
};
