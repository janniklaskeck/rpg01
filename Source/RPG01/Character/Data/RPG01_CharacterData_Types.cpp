// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "RPG01_CharacterData_Types.h"

#include "Tags/RPG01_GameplayTags.h"
#include "Ability/RPG01_GameplayAbility_CharacterAction.h"
#include "Character/RPG01_CharacterAttributeSet.h"
#include "RPG01_CharacterData_Feat.h"


FRPG01_CharacterSheet::FRPG01_CharacterSheet()
{
	SkillAttributeMapping = {
		{ RPG01::SKILL::Acrobatics, RPG01::ATTRIBUTE::Dexterity },
		{ RPG01::SKILL::Arcana, RPG01::ATTRIBUTE::Intelligence },
		{ RPG01::SKILL::Athletics, RPG01::ATTRIBUTE::Strength },
		{ RPG01::SKILL::Crafting, RPG01::ATTRIBUTE::Intelligence },
		{ RPG01::SKILL::Deception, RPG01::ATTRIBUTE::Charisma },
		{ RPG01::SKILL::Diplomacy, RPG01::ATTRIBUTE::Charisma },
		{ RPG01::SKILL::Intimidation, RPG01::ATTRIBUTE::Charisma },
		{ RPG01::SKILL::Medicine, RPG01::ATTRIBUTE::Wisdom },
		{ RPG01::SKILL::Nature, RPG01::ATTRIBUTE::Wisdom },
		{ RPG01::SKILL::Occultism, RPG01::ATTRIBUTE::Intelligence },
		{ RPG01::SKILL::Perception, RPG01::ATTRIBUTE::Wisdom },
		{ RPG01::SKILL::Performance, RPG01::ATTRIBUTE::Charisma },
		{ RPG01::SKILL::Religion, RPG01::ATTRIBUTE::Wisdom },
		{ RPG01::SKILL::Society, RPG01::ATTRIBUTE::Intelligence },
		{ RPG01::SKILL::Stealth, RPG01::ATTRIBUTE::Dexterity },
		{ RPG01::SKILL::Survival, RPG01::ATTRIBUTE::Wisdom },
		{ RPG01::SKILL::Thievery, RPG01::ATTRIBUTE::Dexterity },
		{ RPG01::SAVINGTHROW::Fortitude, RPG01::ATTRIBUTE::Constitution },
		{ RPG01::SAVINGTHROW::Reflex, RPG01::ATTRIBUTE::Dexterity },
		{ RPG01::SAVINGTHROW::Will, RPG01::ATTRIBUTE::Wisdom },
	};

	SkillGameplayAttributeMapping = {
		{ RPG01::SKILL::Acrobatics, URPG01_CharacterAttributeSet::GetAcrobaticsAttribute() },
		{ RPG01::SKILL::Arcana, URPG01_CharacterAttributeSet::GetArcanaAttribute() },
		{ RPG01::SKILL::Athletics, URPG01_CharacterAttributeSet::GetAthleticsAttribute() },
		{ RPG01::SKILL::Crafting, URPG01_CharacterAttributeSet::GetCraftingAttribute() },
		{ RPG01::SKILL::Deception, URPG01_CharacterAttributeSet::GetDeceptionAttribute() },
		{ RPG01::SKILL::Diplomacy, URPG01_CharacterAttributeSet::GetDiplomacyAttribute() },
		{ RPG01::SKILL::Intimidation, URPG01_CharacterAttributeSet::GetIntimidationAttribute() },
		{ RPG01::SKILL::Medicine, URPG01_CharacterAttributeSet::GetMedicineAttribute() },
		{ RPG01::SKILL::Nature, URPG01_CharacterAttributeSet::GetNatureAttribute() },
		{ RPG01::SKILL::Occultism, URPG01_CharacterAttributeSet::GetOccultismAttribute() },
		{ RPG01::SKILL::Perception, URPG01_CharacterAttributeSet::GetPerceptionAttribute() },
		{ RPG01::SKILL::Performance, URPG01_CharacterAttributeSet::GetPerformanceAttribute() },
		{ RPG01::SKILL::Religion, URPG01_CharacterAttributeSet::GetReligionAttribute() },
		{ RPG01::SKILL::Society, URPG01_CharacterAttributeSet::GetSocietyAttribute() },
		{ RPG01::SKILL::Stealth, URPG01_CharacterAttributeSet::GetStealthAttribute() },
		{ RPG01::SKILL::Survival, URPG01_CharacterAttributeSet::GetSurvivalAttribute() },
		{ RPG01::SKILL::Thievery, URPG01_CharacterAttributeSet::GetThieveryAttribute() },
		{ RPG01::SAVINGTHROW::Fortitude, URPG01_CharacterAttributeSet::GetFortitudeAttribute() },
		{ RPG01::SAVINGTHROW::Reflex, URPG01_CharacterAttributeSet::GetReflexAttribute() },
		{ RPG01::SAVINGTHROW::Will, URPG01_CharacterAttributeSet::GetWillAttribute() },
	};

	ProficiencyTraining.Add(RPG01::PROFICIENCY::Weapon_Simple, RPG01::PROFICIENCY::Rank_Untrained);
	ProficiencyTraining.Add(RPG01::PROFICIENCY::Weapon_Martial, RPG01::PROFICIENCY::Rank_Untrained);
	ProficiencyTraining.Add(RPG01::PROFICIENCY::Weapon_Advanced, RPG01::PROFICIENCY::Rank_Untrained);
	ProficiencyTraining.Add(RPG01::PROFICIENCY::Weapon_Unarmed, RPG01::PROFICIENCY::Rank_Untrained);

	ProficiencyTraining.Add(RPG01::PROFICIENCY::Armor_Light, RPG01::PROFICIENCY::Rank_Untrained);
	ProficiencyTraining.Add(RPG01::PROFICIENCY::Armor_Medium, RPG01::PROFICIENCY::Rank_Untrained);
	ProficiencyTraining.Add(RPG01::PROFICIENCY::Armor_Heavy, RPG01::PROFICIENCY::Rank_Untrained);
	ProficiencyTraining.Add(RPG01::PROFICIENCY::Armor_Unarmored, RPG01::PROFICIENCY::Rank_Untrained);

	SavingThrowTraining.Add(RPG01::SAVINGTHROW::Fortitude, RPG01::PROFICIENCY::Rank_Untrained);
	SavingThrowTraining.Add(RPG01::SAVINGTHROW::Reflex, RPG01::PROFICIENCY::Rank_Untrained);
	SavingThrowTraining.Add(RPG01::SAVINGTHROW::Will, RPG01::PROFICIENCY::Rank_Untrained);

	SkillTraining.Add(RPG01::SKILL::Acrobatics, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Arcana, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Athletics, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Crafting, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Deception, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Diplomacy, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Intimidation, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Medicine, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Nature, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Occultism, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Perception, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Performance, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Religion, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Society, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Stealth, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Survival, RPG01::PROFICIENCY::Rank_Untrained);
	SkillTraining.Add(RPG01::SKILL::Thievery, RPG01::PROFICIENCY::Rank_Untrained);
}

int32 FRPG01_CharacterSheet::GetAttributeBoostCount(const FGameplayTag Attribute) const
{
	int32 Count = 0;

	Count += AncestryBoost_1 == Attribute;
	Count += AncestryBoost_2 == Attribute;
	Count += BackgroundBoost_1 == Attribute;
	Count += BackgroundBoost_2 == Attribute;
	Count += ClassBoost == Attribute;

	for (const FGameplayTag FreeBoostAttribute : FreeBoosts)
	{
		Count += FreeBoostAttribute == Attribute;
	}

	return Count;
}

bool FRPG01_CharacterSheet::IsValidCharacterSheet() const
{
	return IsValid(Class) &&
		IsValid(Background) &&
		IsValid(Ancestry) && 
		IsValid(HeritageFeat) && 
		IsValid(AncestryFeat);
}

URPG01_PF2E_LevelSelection::URPG01_PF2E_LevelSelection()
{
	//FillSkillProficiencies();
}

#if WITH_EDITOR

void URPG01_PF2E_LevelSelection::PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const FName PropertyName = PropertyChangedEvent.GetPropertyName();

	if (PropertyName == "SkillProficiencies")
	{
	}
	else if (PropertyName == "Class")
	{
		if (Class)
		{
		}
		else
		{
		}
	}
}

TArray<FString> URPG01_PF2E_LevelSelection::GetChosenAncestryBoosts()
{
	/*TArray<FString> AllAttributeStrings = {
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Strength).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Dexterity).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Constitution).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Intelligence).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Wisdom).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Charisma).ToString(),
	};

	if (!Ancestry)
	{
		return AllAttributeStrings;
	}

	const FString FirstBoost = *UEnum::GetDisplayValueAsText(AncestryBoost_1).ToString();
	const FString SecondBoost = *UEnum::GetDisplayValueAsText(AncestryBoost_2).ToString();
	return { FirstBoost, SecondBoost };*/
	return{};
}

TArray<FString> URPG01_PF2E_LevelSelection::GetForbiddenBackgroundBoosts()
{
/*	TArray<FString> AllAttributeStrings = {
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Strength).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Dexterity).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Constitution).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Intelligence).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Wisdom).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Charisma).ToString(),
	};

	if (!Background)
	{
		return AllAttributeStrings;
	}

	for (const ERPG01_CharacterAttributes Attribute : Background->AbilityBoostSelection)
	{
		AllAttributeStrings.Remove(*UEnum::GetDisplayValueAsText(Attribute).ToString());
	}
	
	AllAttributeStrings.AddUnique(*UEnum::GetDisplayValueAsText(BackgroundBoost_1).ToString());

	return AllAttributeStrings;*/
	return{};
}

TArray<FString> URPG01_PF2E_LevelSelection::GetChosenBackgroundBoosts()
{
	/*TArray<FString> AllAttributeStrings = {
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Strength).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Dexterity).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Constitution).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Intelligence).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Wisdom).ToString(),
		*UEnum::GetDisplayValueAsText(RPG01::ATTRIBUTE::Charisma).ToString(),
	};

	if (!Background)
	{
		return AllAttributeStrings;
	}

	const FString FirstBoost = *UEnum::GetDisplayValueAsText(BackgroundBoost_1).ToString();
	const FString SecondBoost = *UEnum::GetDisplayValueAsText(BackgroundBoost_2).ToString();
	return { FirstBoost, SecondBoost };*/
	return{};
}

TArray<FString> URPG01_PF2E_LevelSelection::GetChosenClassBoost()
{
	/*TArray<FString> AllAttributeStrings = {
		*UEnum::GetDisplayValueAsText(ERPG01_CharacterAttributes::Strength).ToString(),
		*UEnum::GetDisplayValueAsText(ERPG01_CharacterAttributes::Dexterity).ToString(),
		*UEnum::GetDisplayValueAsText(ERPG01_CharacterAttributes::Constitution).ToString(),
		*UEnum::GetDisplayValueAsText(ERPG01_CharacterAttributes::Intelligence).ToString(),
		*UEnum::GetDisplayValueAsText(ERPG01_CharacterAttributes::Wisdom).ToString(),
		*UEnum::GetDisplayValueAsText(ERPG01_CharacterAttributes::Charisma).ToString()
	};

	if (!Class)
	{
		return AllAttributeStrings;
	}

	for (const ERPG01_CharacterAttributes Attribute : Class->KeyAttributeSelection)
	{
		AllAttributeStrings.Remove(*UEnum::GetDisplayValueAsText(Attribute).ToString());
	}

	return AllAttributeStrings;*/
	return{};
}

TArray<FString> URPG01_PF2E_LevelSelection::GetChosenFreeBoosts()
{
	/*const FString FreeBoostString_1 = *UEnum::GetDisplayValueAsText(FreeBoost_1).ToString();
	const FString FreeBoostString_2 = *UEnum::GetDisplayValueAsText(FreeBoost_2).ToString();
	const FString FreeBoostString_3 = *UEnum::GetDisplayValueAsText(FreeBoost_3).ToString();
	const FString FreeBoostString_4 = *UEnum::GetDisplayValueAsText(FreeBoost_4).ToString();

	return { FreeBoostString_1, FreeBoostString_2, FreeBoostString_3, FreeBoostString_4 };*/
	return{};
}

TArray<FString> URPG01_PF2E_LevelSelection::GetBlockedFromSelectionSkills()
{
	TArray<FString> AllSkillStrings;

	//for (int32 Index = 1; Index < (int32)ERPG01_Skill::Thievery; Index++)
	//{
	//	AllSkillStrings.Add(*UEnum::GetDisplayValueAsText((ERPG01_Skill)Index).ToString());
	//}

	return {};
}

void URPG01_PF2E_LevelSelection::FillSkillProficiencies()
{
	/*SkillProficiencies =
	{
		{ ERPG01_Skill::Acrobatics,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Arcana,			{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Athletics,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Crafting,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Deception,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Diplomacy,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Intimidation,	{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Medicine,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Nature,			{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Occultism,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Perception,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Performance,	{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Religion,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Society,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Stealth,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Survival,		{ false, ERPG01_ProficiencyRank::Untrained } },
		{ ERPG01_Skill::Thievery,		{ false, ERPG01_ProficiencyRank::Untrained } },
	};*/
}

#endif

URPG01_CharacterData_SkillDataDataAsset::URPG01_CharacterData_SkillDataDataAsset()
{
	SkillDataMap = {
	{ RPG01::SKILL::Acrobatics, FRPG01_SkillData() },
	{ RPG01::SKILL::Arcana, FRPG01_SkillData() },
	{ RPG01::SKILL::Athletics, FRPG01_SkillData() },
	{ RPG01::SKILL::Crafting, FRPG01_SkillData() },
	{ RPG01::SKILL::Deception, FRPG01_SkillData() },
	{ RPG01::SKILL::Diplomacy, FRPG01_SkillData() },
	{ RPG01::SKILL::Intimidation, FRPG01_SkillData() },
	{ RPG01::SKILL::Medicine, FRPG01_SkillData() },
	{ RPG01::SKILL::Nature, FRPG01_SkillData() },
	{ RPG01::SKILL::Occultism, FRPG01_SkillData() },
	{ RPG01::SKILL::Perception, FRPG01_SkillData() },
	{ RPG01::SKILL::Performance, FRPG01_SkillData() },
	{ RPG01::SKILL::Religion, FRPG01_SkillData() },
	{ RPG01::SKILL::Society, FRPG01_SkillData() },
	{ RPG01::SKILL::Stealth, FRPG01_SkillData() },
	{ RPG01::SKILL::Survival, FRPG01_SkillData() },
	{ RPG01::SKILL::Thievery, FRPG01_SkillData() },
	};
}
