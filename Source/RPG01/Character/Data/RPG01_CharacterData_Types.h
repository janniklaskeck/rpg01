// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"

#include "GameplayTagContainer.h"
#include "AttributeSet.h"

#include "RPG01_CharacterData_Types.generated.h"

class URPG01_PF2E_Feat_Ancestry;
class URPG01_PF2E_Feat_Background;
class URPG01_PF2E_Feat_Class;
class URPG01_GameplayAbility_CharacterAction;
class URPG01_DA_CharacterActionList;
class URPG01_CharacterData_Feat_Ancestry;
class URPG01_CharacterData_Feat_Background;
class URPG01_CharacterData_Feat_Class;
class URPG01_CharacterData_Feat;
class URPG01_CharacterActionDataAsset;

UENUM(BlueprintType)
enum class ERPG01_DieSize : uint8
{
	None = 0,
	D4 = 4,
	D6 = 6,
	D8 = 8,
	D10 = 10,
	D12 = 12,
	D20 = 20,
	D100 = 100
};

UENUM(BlueprintType)
enum class ERPG01_DegreeOfSuccess : uint8
{
	Success = 0,
	Failure,
	CriticalSucces,
	CriticalFailure
};

UENUM(BlueprintType)
enum class ERPG01_Rarity : uint8
{
	Common = 0,
	Uncommon,
	Rare,
	Unique
};

UENUM(BlueprintType)
enum class ERPG01_CharacterSize : uint8
{
	Tiny = 0,
	Small,
	Medium,
	Large,
	Huge,
	Gargantuan
};

UENUM(BlueprintType)
enum class ERPG01_Item_Type : uint8
{
	None = 0,
	Usable,
	Consumable,
	Currency,
	Misc,

	Weapon_1H,
	Weapon_2H,
	Shield,
	Armor,
};

USTRUCT(BlueprintType)
struct FRPG01_CharacterSheet
{
	GENERATED_BODY()

public:

	FRPG01_CharacterSheet();

public:

	int32 GetAttributeBoostCount(const FGameplayTag Attribute) const;

	bool IsValidCharacterSheet() const;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText CharacterName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 Level = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat_Ancestry> Ancestry;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat_Background> Background;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat_Class> Class;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat> HeritageFeat;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat> AncestryFeat;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterData_Feat*> ClassFeats;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterData_Feat*> SkillFeats;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterData_Feat*> GeneralFeats;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Skill,RPG01.Proficiency.Rank"))
	TMap<FGameplayTag, FGameplayTag> SkillTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.SavingThrow,RPG01.Proficiency.Rank"))
	TMap<FGameplayTag, FGameplayTag> SavingThrowTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Proficiency.Armor,RPG01.Proficiency.Weapon,RPG01.Proficiency.Rank,RPG01.Proficiency.SpellAttack"))
	TMap<FGameplayTag, FGameplayTag> ProficiencyTraining;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_SkillDataDataAsset> SkillActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_DA_CharacterActionList> DefaultActionList;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	FGameplayTag AncestryBoost_1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	FGameplayTag AncestryBoost_2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	FGameplayTag BackgroundBoost_1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	FGameplayTag BackgroundBoost_2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	FGameplayTag ClassBoost;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Attribute"))
	TArray<FGameplayTag> FreeBoosts;

	TMap<FGameplayTag, FGameplayTag> SkillAttributeMapping;

	TMap<FGameplayTag, FGameplayAttribute> SkillGameplayAttributeMapping;
	
};

USTRUCT(BlueprintType)
struct FRPG01_SkillData
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<TObjectPtr<URPG01_CharacterActionDataAsset>> UntrainedActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<TObjectPtr<URPG01_CharacterActionDataAsset>> TrainedActions;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterData_SkillDataDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:

	URPG01_CharacterData_SkillDataDataAsset();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (Categories = "RPG01.Skill"))
	TMap<FGameplayTag, FRPG01_SkillData> SkillDataMap;

};


//////////////////////////////////////////////////////////////////////////

#pragma region LevelSelection
UCLASS(BlueprintType)
class RPG01_API URPG01_PF2E_LevelSelection : public UDataAsset
{
	GENERATED_BODY()
public:

	URPG01_PF2E_LevelSelection();

#if WITH_EDITOR

	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;

#endif

public:
	// First level has special selections

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat_Ancestry> Ancestry;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat_Background> Background;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat_Class> Class;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat> HeritageFeat;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Feat> AncestryFeat;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterData_Feat*> ClassFeats;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterData_Feat*> SkillFeats;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterData_Feat*> GeneralFeats;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues= "GetChosenAncestryBoosts"))
	FGameplayTag AncestryBoost_1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenAncestryBoosts"))
	FGameplayTag AncestryBoost_2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetForbiddenBackgroundBoosts"))
	FGameplayTag BackgroundBoost_1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenBackgroundBoosts"))
	FGameplayTag BackgroundBoost_2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenClassBoost"))
	FGameplayTag ClassBoost;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenFreeBoosts"))
	FGameplayTag FreeBoost_1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenFreeBoosts"))
	FGameplayTag FreeBoost_2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenFreeBoosts"))
	FGameplayTag FreeBoost_3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetChosenFreeBoosts"))
	FGameplayTag FreeBoost_4;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (GetRestrictedEnumValues = "GetBlockedFromSelectionSkills"))
	FGameplayTag SkillSelection;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (ForceInlineRow))
	TMap<FGameplayTag, FGameplayTag> SkillProficiencies;

public:

private:

#if WITH_EDITOR

	UFUNCTION()
	TArray<FString> GetChosenAncestryBoosts();

	UFUNCTION()
	TArray<FString> GetForbiddenBackgroundBoosts();

	UFUNCTION()
	TArray<FString> GetChosenBackgroundBoosts();

	UFUNCTION()
	TArray<FString> GetChosenClassBoost();

	UFUNCTION()
	TArray<FString> GetChosenFreeBoosts();

	UFUNCTION()
	TArray<FString> GetBlockedFromSelectionSkills();

	void FillSkillProficiencies();

#endif

};
#pragma endregion LevelSelection