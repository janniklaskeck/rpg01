// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RPG01_CharacterActionDataAsset.generated.h"

class URPG01_GameplayAbility_CharacterAction;

UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterActionDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	// Editor only function
	UFUNCTION(BlueprintCallable, meta = (CallInEditor))
	void SetData(FText Name, TSubclassOf<URPG01_GameplayAbility_CharacterAction> ActionClass)
	{
		ActionName = Name;
		GrantedAbility = ActionClass;
	}

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText ActionName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	bool bIsClassAction = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TSubclassOf<URPG01_GameplayAbility_CharacterAction> GrantedAbility;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	bool bIsReaction = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	bool bUseCustomActionCost = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01", meta = (ClampMin = 0, ClampMax = 3, EditCondition = "!bIsReaction && !bUseCustomActionCost"))
	int32 ActionCost = 1;
};

UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterSpellActionDataAsset : public URPG01_CharacterActionDataAsset
{
	GENERATED_BODY()

public:
};

UCLASS()
class RPG01_API URPG01_DA_CharacterActionList : public UDataAsset
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_CharacterActionDataAsset*> Actions;

};
