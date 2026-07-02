// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Character/Data/RPG01_CharacterData_Types.h"
#include "RPG01_InventoryItem.generated.h"

UCLASS(BlueprintType)
class RPG01_API URPG01_InventoryItemDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText Name;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTagContainer TraitTags;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	ERPG01_Rarity Rarity = ERPG01_Rarity::Common;

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	ERPG01_Item_Type Type = ERPG01_Item_Type::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTag ItemGroupTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTag ProficiencyTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 Price = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 Bulk = 0;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_InventoryItem_WeaponDataAsset : public URPG01_InventoryItemDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 RequiredHands = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	float Range = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	ERPG01_DieSize DamageDieSize = ERPG01_DieSize::D4;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FGameplayTag DamageType;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_InventoryItem_ArmorDataAsset : public URPG01_InventoryItemDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 ArmorClassBonus = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 ArmorClassDexterityCap = -1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 CheckPenality = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 SpeedPenalty = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 StrengthModifierRequirement = 0;

};

UCLASS(BlueprintType)
class RPG01_API URPG01_InventoryItem_ShieldDataAsset : public URPG01_InventoryItemDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 Hardness = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 HP = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	int32 SpeedPenalty = 0;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_InventoryItemInstance : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure)
	URPG01_InventoryItem_ArmorDataAsset* GetArmorItemData() const
	{
		return GetItemData<URPG01_InventoryItem_ArmorDataAsset>();
	}

	UFUNCTION(BlueprintPure)
	URPG01_InventoryItem_ShieldDataAsset* GetShieldItemData() const
	{
		return GetItemData<URPG01_InventoryItem_ShieldDataAsset>();
	}

	UFUNCTION(BlueprintPure)
	URPG01_InventoryItem_WeaponDataAsset* GetWeaponItemData() const
	{
		return GetItemData<URPG01_InventoryItem_WeaponDataAsset>();
	}

	template<typename T>
	T* GetItemData() const
	{
		return Cast<T>(ItemArchetype);
	}

public:

	UPROPERTY(BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<URPG01_InventoryItemDataAsset> ItemArchetype;
};
