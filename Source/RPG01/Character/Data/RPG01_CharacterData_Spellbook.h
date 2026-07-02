// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"

#include "RPG01_CharacterData_Spellbook.generated.h"

class URPG01_CharacterSpellActionDataAsset;

USTRUCT()
struct FRPG01_SpellList
{
	GENERATED_BODY()
public:

	UPROPERTY(EditAnywhere, Category = "RPG01")
	TArray<URPG01_CharacterSpellActionDataAsset*> KnownSpells;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	TArray<URPG01_CharacterSpellActionDataAsset*> PreparedSpells;

	// Tracks actual usage
	UPROPERTY(Transient)
	TArray<URPG01_CharacterSpellActionDataAsset*> PreparedSpellsCache;
};

UCLASS(EditInlineNew, DefaultToInstanced, Blueprintable, BlueprintType)
class URPG01_CharacterData_Spellbook : public UObject
{
	GENERATED_BODY()
public:

	const TArray<URPG01_CharacterSpellActionDataAsset*>& GetKnownSpells(const int32 Rank) const;

	const TArray<URPG01_CharacterSpellActionDataAsset*>& GetPreparedSpells(const int32 Rank) const;

	const TArray<URPG01_CharacterSpellActionDataAsset*>& GetPreparedSpellsCache(const int32 Rank) const;

	bool CanConsumeSpellAtRank(URPG01_CharacterSpellActionDataAsset* SpellData, const int32 Rank) const;

	bool ConsumeSpellAtRank(URPG01_CharacterSpellActionDataAsset* SpellData, const int32 Rank);

private:

	TArray<URPG01_CharacterSpellActionDataAsset*>& GetPreparedSpellsCache(const int32 Rank);

private:

	static FRPG01_SpellList EmptySpellList;

	UPROPERTY(EditAnywhere, Category = "RPG01")
	TMap<int32, FRPG01_SpellList> SpellListPerRank;
	
};
