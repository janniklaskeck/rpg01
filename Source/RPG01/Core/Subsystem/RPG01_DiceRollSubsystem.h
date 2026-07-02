// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "Character/Data/RPG01_CharacterData_Types.h"
#include "RPG01_DiceRollSubsystem.generated.h"

class ARPG01_PlayerController;
class ARPG01_HUD_Game;
class URPG01_Widget_GameHUD;

UENUM(BlueprintType)
enum class ERPG01_DiceRollLogType : uint8
{
	Secret = 0,
	Log,
	InWorld,
	ShowInUI
};

UENUM(BlueprintType)
enum class ERPG01_DiceRollType : uint8
{
	Check = 0, // Roll against a DC, numbers usually not important only the degree of success
	Raw // Roll without DC, resulting number is important
};

USTRUCT(BlueprintType)
struct FRPG01_DiceRollParams
{
	GENERATED_BODY()
public:

	void CalculateDegreeOfSuccess()
	{
		const int32 Delta = RollResult - DC;
		if (FMath::Abs(Delta) >= 10)
		{
			DegreeOfSuccess = Delta > 0 ? ERPG01_DegreeOfSuccess::CriticalSucces : ERPG01_DegreeOfSuccess::CriticalFailure;
		}
		else
		{
			DegreeOfSuccess = Delta >= 0 ? ERPG01_DegreeOfSuccess::Success : ERPG01_DegreeOfSuccess::Failure;
		}
	}

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERPG01_DiceRollType RollType = ERPG01_DiceRollType::Check;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TWeakObjectPtr<AActor> Source;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TWeakObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERPG01_DieSize DieSize = ERPG01_DieSize::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RollResult = -1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseRollResult = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RollModifier = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 DC = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseDC = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 DCModifier = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERPG01_DegreeOfSuccess DegreeOfSuccess = ERPG01_DegreeOfSuccess::Failure;

};

UCLASS()
class RPG01_API URPG01_DiceRollSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:

	virtual void PlayerControllerChanged(APlayerController* NewPlayerController) override;


public:

	UFUNCTION(BlueprintCallable)
	void CompleteDiceRoll(const FRPG01_DiceRollParams& Result);

public:

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	ERPG01_DegreeOfSuccess RollSkillCheck(
		ARPG01_Character_Base* Character,
		UPARAM(meta = (Categories = "RPG01.Skill")) const FGameplayTag Skill,
		const int32 DC, 
		const ERPG01_DiceRollLogType RollLogType = ERPG01_DiceRollLogType::ShowInUI);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	ERPG01_DegreeOfSuccess RollSkillCheckWithSave(
		ARPG01_Character_Base* SourceCharacter,
		ARPG01_Character_Base* TargetCharacter,
		UPARAM(meta = (Categories = "RPG01.Skill")) const FGameplayTag Skill,
		UPARAM(meta = (Categories = "RPG01.SavingThrow")) const FGameplayTag SavingThrow,
		const ERPG01_DiceRollLogType RollLogType = ERPG01_DiceRollLogType::ShowInUI);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	ERPG01_DegreeOfSuccess RollWeaponAttack(
		ARPG01_Character_Base* SourceCharacter,
		ARPG01_Character_Base* TargetCharacter,
		URPG01_InventoryItemInstance* WeaponItem,
		const ERPG01_DiceRollLogType RollLogType = ERPG01_DiceRollLogType::InWorld);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	int32 RollWeaponDamage(
		ARPG01_Character_Base* Character,
		ARPG01_Character_Base* TargetCharacter,
		URPG01_InventoryItemInstance* WeaponItem);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	ERPG01_DegreeOfSuccess RollSpellAttack(
		ARPG01_Character_Base* SourceCharacter,
		ARPG01_Character_Base* TargetCharacter,
		const ERPG01_DiceRollLogType RollLogType = ERPG01_DiceRollLogType::InWorld);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	int32 RollSpellDamage(
		ARPG01_Character_Base* SourceCharacter,
		ARPG01_Character_Base* TargetCharacter,
		const ERPG01_DieSize DiceSize,
		const int32 DiceCount);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	ERPG01_DegreeOfSuccess RollSavingThrow(
		ARPG01_Character_Base* Character,
		UPARAM(meta = (Categories = "RPG01.SavingThrow")) const FGameplayTag SavingThrow,
		const int32 DC, 
		const ERPG01_DiceRollLogType RollLogType = ERPG01_DiceRollLogType::InWorld);

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	int32 RollInitiative(ARPG01_Character_Base* Character);

private:

	void ShowDiceRoll(const FRPG01_DiceRollParams& Params, const ERPG01_DiceRollLogType RollLogType);

	void AddRollToLog(const FRPG01_DiceRollParams& Params);

	void ShowDiceRollInWorld(const FRPG01_DiceRollParams& Params);

	template<int32 DieSize, int32 DieCount>
	static int32 RollDice()
	{
		static_assert(DieSize > 0 && DieSize <= 100);
		static_assert(DieCount > 0);

		int32 Result = 0;
		for (int32 Index = 0; Index < DieCount; Index++)
		{
			Result += FMath::RandRange(1, DieSize);
		}

		return Result;
	}

	template<int32 DieCount>
	static int32 RollDice(const int32 DieSize)
	{
		ensure(DieSize > 0 && DieSize <= 100);
		static_assert(DieCount > 0);

		int32 Result = 0;
		for (int32 Index = 0; Index < DieCount; Index++)
		{
			Result += FMath::RandRange(1, DieSize);
		}

		return Result;
	}

	static int32 RollDice(const int32 DieSize, const int32 DieCount)
	{
		ensure(DieSize > 0 && DieSize <= 100);
		ensure(DieCount > 0);

		int32 Result = 0;
		for (int32 Index = 0; Index < DieCount; Index++)
		{
			Result += FMath::RandRange(1, DieSize);
		}

		return Result;
	}

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDiceRollCompleteDelegate, const FRPG01_DiceRollParams&, Result);

	UPROPERTY(BlueprintAssignable)
	FDiceRollCompleteDelegate OnDiceRollCompleted;

private:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_PlayerController> PlayerController;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_HUD_Game> HUD;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_Widget_GameHUD> GameHUDWidget;

};
