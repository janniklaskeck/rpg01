// Copyright (c) 2026, Jan-Niklas Keck


#include "Core/Subsystem/RPG01_DiceRollSubsystem.h"

#include "Character/RPG01_CharacterSheetComponent.h"
#include "Player/RPG01_PlayerController.h"
#include "Tags/RPG01_GameplayTags.h"
#include "UI/RPG01_HUD_Game.h"
#include "UI/RPG01_Widget_DiceRoll.h"
#include "UI/RPG01_Widget_GameHUD.h"
#include "Util/RPG01_GameplayStatics.h"
#include "UI/RPG01_Widget_ActionLog.h"

#include "GameplayTagContainer.h"
#include "Character/RPG01_Character_Base.h"
#include "Inventory/RPG01_InventoryItem.h"
#include "UI/RPG01_Widget3D_Character.h"

void URPG01_DiceRollSubsystem::PlayerControllerChanged(APlayerController* NewPlayerController)
{
	Super::PlayerControllerChanged(NewPlayerController);

	PlayerController = Cast<ARPG01_PlayerController>(NewPlayerController);
}

void URPG01_DiceRollSubsystem::ShowDiceRoll(const FRPG01_DiceRollParams& Params, const ERPG01_DiceRollLogType RollType)
{
	if (!IsValid(PlayerController))
	{
		return;
	}

	HUD = URPG01_GameplayStatics::GetHUD(PlayerController);
	if (!ensure(HUD))
	{
		return;
	}

	GameHUDWidget = HUD->GetGameHUDWidget();
	if (!ensure(GameHUDWidget))
	{
		return;
	}

	URPG01_Widget_DiceRoll* DiceRollWidget = GameHUDWidget->GetDiceRollWidget();
	check(DiceRollWidget);

	if (RollType == ERPG01_DiceRollLogType::ShowInUI)
	{
		DiceRollWidget->ShowDiceRoll(Params);
	}
	else if (RollType == ERPG01_DiceRollLogType::InWorld)
	{
		ShowDiceRollInWorld(Params);
	}

	if (RollType != ERPG01_DiceRollLogType::Secret)
	{
		AddRollToLog(Params);
	}
}

void URPG01_DiceRollSubsystem::AddRollToLog(const FRPG01_DiceRollParams& Params)
{
	URPG01_Widget_ActionLog* ActionLogWidget = GameHUDWidget->GetActionLogWidget();
	check(ActionLogWidget);

	ActionLogWidget->AddEntry(Params.Source.Get(), Params.Target.Get(), Params.RollResult, Params.BaseDC);
}

void URPG01_DiceRollSubsystem::ShowDiceRollInWorld(const FRPG01_DiceRollParams& Params)
{
	ARPG01_Character_Base* SourceCharacter = Cast<ARPG01_Character_Base>(Params.Source.Get());
	if (SourceCharacter)
	{
		SourceCharacter->GetCharacterWidget()->ShowDiceRoll(Params);
	}
}

void URPG01_DiceRollSubsystem::CompleteDiceRoll(const FRPG01_DiceRollParams& Result)
{
	OnDiceRollCompleted.Broadcast(Result);
}

ERPG01_DegreeOfSuccess URPG01_DiceRollSubsystem::RollSkillCheck(
	ARPG01_Character_Base* Character, 
	const FGameplayTag Skill,
	const int32 DC, 
	const ERPG01_DiceRollLogType RollLogType)
{
	if (!Character)
	{
		return ERPG01_DegreeOfSuccess::Failure;
	}

	const int32 BaseRoll = RollDice<20, 1>();
	const int32 SkillModifier = Character->GetCharacterSheetComponent()->GetSkillModifier(Skill);

	const int32 Result = BaseRoll + SkillModifier;

	FRPG01_DiceRollParams Params;
	Params.Source = Character;
	Params.DieSize = ERPG01_DieSize::D20;
	Params.BaseRollResult = BaseRoll;
	Params.RollResult = Result;
	Params.RollModifier = SkillModifier;
	Params.BaseDC = Params.DC = DC;
	Params.CalculateDegreeOfSuccess();
	ShowDiceRoll(Params, RollLogType);

	return Params.DegreeOfSuccess;
}

ERPG01_DegreeOfSuccess URPG01_DiceRollSubsystem::RollSkillCheckWithSave(
	ARPG01_Character_Base* SourceCharacter,
	ARPG01_Character_Base* TargetCharacter,
	const FGameplayTag Skill,
	const FGameplayTag SavingThrow,
	const ERPG01_DiceRollLogType RollLogType)
{
	if (!SourceCharacter || !TargetCharacter)
	{
		return ERPG01_DegreeOfSuccess::Failure;
	}

	const int32 BaseRoll = RollDice<20, 1>();
	const int32 SkillModifier = SourceCharacter->GetCharacterSheetComponent()->GetSkillModifier(Skill);

	const int32 Result = BaseRoll + SkillModifier;

	const int32 SavingThrowModifier = TargetCharacter->GetCharacterSheetComponent()->GetSavingThrowModifier(SavingThrow);

	FRPG01_DiceRollParams Params;
	Params.Source = SourceCharacter;
	Params.Target = TargetCharacter;
	Params.DieSize = ERPG01_DieSize::D20;
	Params.BaseRollResult = BaseRoll;
	Params.RollResult = Result;
	Params.RollModifier = SkillModifier;
	Params.BaseDC = 10;
	Params.DCModifier = SavingThrowModifier;
	Params.DC = 10 + SavingThrowModifier;
	Params.CalculateDegreeOfSuccess();
	ShowDiceRoll(Params, RollLogType);

	return Params.DegreeOfSuccess;
}

ERPG01_DegreeOfSuccess URPG01_DiceRollSubsystem::RollWeaponAttack(
	ARPG01_Character_Base* Character,
	ARPG01_Character_Base* TargetCharacter,
	URPG01_InventoryItemInstance* WeaponItem,
	const ERPG01_DiceRollLogType RollLogType)
{
	if (!Character || !TargetCharacter)
	{
		return ERPG01_DegreeOfSuccess::Failure;
	}

	URPG01_CharacterSheetComponent* SourceSheetComponent = Character->GetCharacterSheetComponent();

	const int32 BaseRoll = RollDice<20, 1>();

	FGameplayTag ProficiencyTag;
	FGameplayTag WeaponAttackAttribute = RPG01::ATTRIBUTE::Strength; // Strength as default, might be overwritten below

	if (WeaponItem)
	{
		URPG01_InventoryItem_WeaponDataAsset* WeaponData = WeaponItem->GetWeaponItemData();
		if (!WeaponData)
		{
			return ERPG01_DegreeOfSuccess::Failure;
		}

		ProficiencyTag = WeaponData->ProficiencyTag;

		const FGameplayTagContainer RangedAttackTags;
		if (WeaponData->ItemGroupTag.MatchesAny(RangedAttackTags) || WeaponData->TraitTags.HasAny(RangedAttackTags))
		{
			WeaponAttackAttribute = RPG01::ATTRIBUTE::Dexterity;
		}
		else
		{
			if (WeaponData->TraitTags.HasTag(RPG01::WEAPON_TRAIT::Finesse))
			{
				const int32 StrengthMod = SourceSheetComponent->GetAttributeModifier(RPG01::ATTRIBUTE::Strength);
				const int32 DexMod = SourceSheetComponent->GetAttributeModifier(RPG01::ATTRIBUTE::Dexterity);
				if (DexMod > StrengthMod)
				{
					WeaponAttackAttribute = RPG01::ATTRIBUTE::Dexterity;
				}
			}
		}
	}
	else
	{
		// No weapon == Unarmed attack
		ProficiencyTag = RPG01::PROFICIENCY::Weapon_Unarmed;
	}

	const int32 ProficiencyModifier = SourceSheetComponent->GetProficiencyModifier(ProficiencyTag);
	const int32 AttributeModifier = SourceSheetComponent->GetAttributeModifier(WeaponAttackAttribute);

	const int32 Result = BaseRoll + ProficiencyModifier + AttributeModifier;

	URPG01_CharacterSheetComponent* TargetSheetComponent = Character->GetCharacterSheetComponent();

	const int32 ArmorClassModifier = 0; // TODO bonus effects
	const int32 BaseArmorClass = TargetSheetComponent->GetArmorClass();
	const int32 ArmorClass = BaseArmorClass + ArmorClassModifier;

	FRPG01_DiceRollParams Params;
	Params.Source = Character;
	Params.Target = TargetCharacter;
	Params.DieSize = ERPG01_DieSize::D20;
	Params.BaseRollResult = BaseRoll;
	Params.RollResult = Result;
	Params.RollModifier = AttributeModifier + ProficiencyModifier;
	Params.BaseDC = BaseArmorClass;
	Params.DCModifier = ArmorClassModifier;
	Params.DC = ArmorClass;
	Params.CalculateDegreeOfSuccess();
	ShowDiceRoll(Params, RollLogType);

	return Params.DegreeOfSuccess;
}

int32 URPG01_DiceRollSubsystem::RollWeaponDamage(
	ARPG01_Character_Base* Character,
	ARPG01_Character_Base* TargetCharacter,
	URPG01_InventoryItemInstance* WeaponItem)
{
	if (!Character || !WeaponItem)
	{
		return -1;
	}

	URPG01_InventoryItem_WeaponDataAsset* WeaponData = WeaponItem->GetWeaponItemData();
	if (!WeaponData)
	{
		return -1;
	}

	URPG01_CharacterSheetComponent* SheetComponent = Character->GetCharacterSheetComponent();

	const int32 BaseRoll = RollDice<1>((int32)WeaponData->DamageDieSize);

	FGameplayTag WeaponDamageAttribute = RPG01::ATTRIBUTE::Strength; // Strength as default, might be overwritten below
	int32 AttributeModifier = SheetComponent->GetAttributeModifier(WeaponDamageAttribute);

	const FGameplayTagContainer RangedAttackTags;
	if (WeaponData->ItemGroupTag.MatchesAny(RangedAttackTags))
	{
		const FGameplayTag PropulsiveTag;
		if (WeaponData->TraitTags.HasTag(PropulsiveTag))
		{
			AttributeModifier = FMath::RoundHalfToZero(AttributeModifier / 2.f);
		}
	}

	const int32 Result = BaseRoll + AttributeModifier;

	FRPG01_DiceRollParams Params;
	Params.RollType = ERPG01_DiceRollType::Raw;
	Params.Source = Character;
	Params.Target = TargetCharacter;
	Params.DieSize = WeaponData->DamageDieSize;
	Params.BaseRollResult = BaseRoll;
	Params.RollResult = Result;
	Params.RollModifier = AttributeModifier;
	ShowDiceRoll(Params, ERPG01_DiceRollLogType::InWorld);

	return Result;
}

ERPG01_DegreeOfSuccess URPG01_DiceRollSubsystem::RollSpellAttack(
	ARPG01_Character_Base* SourceCharacter, 
	ARPG01_Character_Base* TargetCharacter, 
	const ERPG01_DiceRollLogType RollLogType)
{
	if (!SourceCharacter || !TargetCharacter)
	{
		return ERPG01_DegreeOfSuccess::Failure;
	}
	URPG01_CharacterSheetComponent* SourceSheetComponent = SourceCharacter->GetCharacterSheetComponent();

	const int32 BaseRoll = RollDice<20, 1>();

	const int32 ProficiencyModifier = SourceSheetComponent->GetProficiencyModifier(RPG01::PROFICIENCY::SpellAttack);
	const int32 AttributeModifier = SourceSheetComponent->GetSpellAttackAttributeModifier();

	const int32 Result = BaseRoll + ProficiencyModifier + AttributeModifier;

	URPG01_CharacterSheetComponent* TargetSheetComponent = TargetCharacter->GetCharacterSheetComponent();

	const int32 ArmorClassModifier = 0; // TODO bonus effects
	const int32 BaseArmorClass = TargetSheetComponent->GetArmorClass();
	const int32 ArmorClass = BaseArmorClass + ArmorClassModifier;

	FRPG01_DiceRollParams Params;
	Params.Source = SourceCharacter;
	Params.Target = TargetCharacter;
	Params.DieSize = ERPG01_DieSize::D20;
	Params.BaseRollResult = BaseRoll;
	Params.RollResult = Result;
	Params.RollModifier = AttributeModifier + ProficiencyModifier;
	Params.BaseDC = BaseArmorClass;
	Params.DCModifier = ArmorClassModifier;
	Params.DC = ArmorClass;
	Params.CalculateDegreeOfSuccess();
	ShowDiceRoll(Params, RollLogType);

	return Params.DegreeOfSuccess;
}

int32 URPG01_DiceRollSubsystem::RollSpellDamage(
	ARPG01_Character_Base* SourceCharacter,
	ARPG01_Character_Base* TargetCharacter,
	const ERPG01_DieSize DiceSize, 
	const int32 DiceCount)
{
	if (!SourceCharacter || !TargetCharacter)
	{
		return -1;
	}

	const int32 Result = RollDice(static_cast<const int32>(DiceSize), DiceCount);

	FRPG01_DiceRollParams Params;
	Params.RollType = ERPG01_DiceRollType::Raw;
	Params.Source = SourceCharacter;
	Params.Target = TargetCharacter;
	Params.DieSize = DiceSize;
	Params.BaseRollResult = Result;
	Params.RollResult = Result;
	ShowDiceRoll(Params, ERPG01_DiceRollLogType::InWorld);

	return Result;
}

ERPG01_DegreeOfSuccess URPG01_DiceRollSubsystem::RollSavingThrow(
	ARPG01_Character_Base* Character,
	const FGameplayTag SavingThrow, 
	const int32 DC,
	const ERPG01_DiceRollLogType RollLogType)
{
	if (!Character)
	{
		return ERPG01_DegreeOfSuccess::Failure;
	}

	const int32 BaseRoll = RollDice<20, 1>();

	const int32 SavingThrowModifier = Character->GetCharacterSheetComponent()->GetSavingThrowModifier(SavingThrow);

	const int32 Result = BaseRoll + SavingThrowModifier;

	FRPG01_DiceRollParams Params;
	Params.Source = Character;
	Params.DieSize = ERPG01_DieSize::D20;
	Params.BaseRollResult = BaseRoll;
	Params.RollResult = Result;
	Params.RollModifier = SavingThrowModifier;
	Params.BaseDC = Params.DC = DC;
	Params.CalculateDegreeOfSuccess();
	ShowDiceRoll(Params, RollLogType);

	return Params.DegreeOfSuccess;
}

int32 URPG01_DiceRollSubsystem::RollInitiative(ARPG01_Character_Base* Character)
{
	if (!Character)
	{
		return -1;
	}

	URPG01_CharacterSheetComponent* SheetComponent = Character->GetCharacterSheetComponent();

	const int32 BaseRoll = RollDice<20, 1>();

	// TODO different initiative modifiers depending on situation
	const FGameplayTag SkillModifierTag = RPG01::SKILL::Perception;
	const int32 SkillModifier = SheetComponent->GetSkillModifier(SkillModifierTag);

	const int32 Result = BaseRoll + SkillModifier;

	FRPG01_DiceRollParams Params;
	Params.RollType = ERPG01_DiceRollType::Raw;
	Params.Source = Character;
	Params.DieSize = ERPG01_DieSize::D20;
	Params.BaseRollResult = BaseRoll;
	Params.RollModifier = SkillModifier;
	Params.RollResult = Result;
	ShowDiceRoll(Params, ERPG01_DiceRollLogType::InWorld);

	return Result;
}
