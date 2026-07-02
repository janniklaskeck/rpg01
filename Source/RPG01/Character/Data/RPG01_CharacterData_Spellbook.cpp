// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "RPG01_CharacterData_Spellbook.h"

#include "Ability/RPG01_CharacterActionDataAsset.h"

FRPG01_SpellList URPG01_CharacterData_Spellbook::EmptySpellList;

const TArray<URPG01_CharacterSpellActionDataAsset*>& URPG01_CharacterData_Spellbook::GetKnownSpells(const int32 Rank) const
{
	const FRPG01_SpellList* SpellListPtr = SpellListPerRank.Find(Rank);
	if (!SpellListPtr)
	{
		return EmptySpellList.KnownSpells;
	}

	return SpellListPtr->KnownSpells;
}

const TArray<URPG01_CharacterSpellActionDataAsset*>& URPG01_CharacterData_Spellbook::GetPreparedSpells(const int32 Rank) const
{
	const FRPG01_SpellList* SpellListPtr = SpellListPerRank.Find(Rank);
	if (!SpellListPtr)
	{
		return EmptySpellList.PreparedSpells;
	}

	return SpellListPtr->PreparedSpells;
}

const TArray<URPG01_CharacterSpellActionDataAsset*>& URPG01_CharacterData_Spellbook::GetPreparedSpellsCache(const int32 Rank) const
{
	const FRPG01_SpellList* SpellListPtr = SpellListPerRank.Find(Rank);
	if (!SpellListPtr)
	{
		return EmptySpellList.PreparedSpellsCache;
	}

	return SpellListPtr->PreparedSpellsCache;
}

TArray<URPG01_CharacterSpellActionDataAsset*>& URPG01_CharacterData_Spellbook::GetPreparedSpellsCache(const int32 Rank)
{
	FRPG01_SpellList* SpellListPtr = SpellListPerRank.Find(Rank);
	if (!SpellListPtr)
	{
		return EmptySpellList.PreparedSpellsCache;
	}

	return SpellListPtr->PreparedSpellsCache;
}

bool URPG01_CharacterData_Spellbook::CanConsumeSpellAtRank(URPG01_CharacterSpellActionDataAsset* SpellData, const int32 Rank) const
{
	const TArray<URPG01_CharacterSpellActionDataAsset*>& PreparedSpellsCache = GetPreparedSpellsCache(Rank);
	const bool bSpellInCache = PreparedSpellsCache.Contains(SpellData);

	return bSpellInCache;
}

bool URPG01_CharacterData_Spellbook::ConsumeSpellAtRank(URPG01_CharacterSpellActionDataAsset* SpellData, const int32 Rank)
{
	TArray<URPG01_CharacterSpellActionDataAsset*>& PreparedSpellsCache = GetPreparedSpellsCache(Rank);
	const bool bSpellInCache = PreparedSpellsCache.Contains(SpellData);
	if (!bSpellInCache)
	{
		return false;
	}

	PreparedSpellsCache.RemoveSingleSwap(SpellData);

	return true;
}
