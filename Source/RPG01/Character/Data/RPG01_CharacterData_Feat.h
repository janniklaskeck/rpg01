// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RPG01_CharacterData_Types.h"
#include "RPG01_CharacterData_Feat.generated.h"


UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterData_Feat : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText Name;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTagContainer TraitTags;

	// Trait tag this feat grants to the character when taken
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTagContainer GrantedFeatTraitTags;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	ERPG01_Rarity Rarity = ERPG01_Rarity::Common;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (EditCondition = bCanHaveChildFeats))
	TArray<URPG01_CharacterData_Feat*> ChildFeats;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterActionDataAsset> FeatAction;

protected:

	UPROPERTY()
	bool bCanHaveChildFeats = false;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterData_Feat_Ancestry : public URPG01_CharacterData_Feat
{
	GENERATED_BODY()

	URPG01_CharacterData_Feat_Ancestry()
	{
		bCanHaveChildFeats = true;
	}

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 BaseHP = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	ERPG01_CharacterSize CharacterSize = ERPG01_CharacterSize::Medium;

	// Defined in feet
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 Speed = 25;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 FreeBoosts = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	TArray<FGameplayTag> AbilityBoosts;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	TArray<FGameplayTag> AbilityFlaws;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTagContainer AvailableLanguages;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterData_Feat_Background : public URPG01_CharacterData_Feat
{
	GENERATED_BODY()

	URPG01_CharacterData_Feat_Background()
	{
		bCanHaveChildFeats = true;
	}

public:

	// Each background provides 1 free boost and another with limited selection 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	TArray<FGameplayTag> AbilityBoostSelection;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Skill"))
	FGameplayTag TrainedSkill;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat> BackgroundFeat;

};

UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterData_Feat_Class : public URPG01_CharacterData_Feat
{
	GENERATED_BODY()

	URPG01_CharacterData_Feat_Class()
	{
		bCanHaveChildFeats = true;
	}

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	TArray<FGameplayTag> KeyAttributeSelection;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 BaseHP = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Rank"))
	FGameplayTag ClassDCTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 FirstLevelClassFeats = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 FirstLevelSkillFeats = 0;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Rank"))
	FGameplayTag PerceptionTraining;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Rank"))
	FGameplayTag FortitudeTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Rank"))
	FGameplayTag ReflexTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Rank"))
	FGameplayTag WillTraining;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG.Skill,RPG01.Proficiency.Rank"))
	TMap<FGameplayTag, FGameplayTag> TrainedSkillSelection;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 ExtraTrainedSkills = 3;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	FGameplayTag SpellAttackAttribute;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Rank"))
	FGameplayTag SpellAttackTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG.Proficiency.Armor,RPG01.Proficiency.Rank"))
	TMap<FGameplayTag, FGameplayTag> WeaponArmorTraining;

};

