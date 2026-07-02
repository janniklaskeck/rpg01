// Copyright (c) 2026, Jan-Niklas Keck


#include "Character/RPG01_CharacterSheetComponent.h"

#include "Ability/RPG01_CharacterActionDataAsset.h"
#include "Ability/RPG01_GameplayAbility_CharacterAction.h"
#include "Data/RPG01_CharacterData_Feat.h"
#include "Inventory/RPG01_InventoryComponent_Character.h"
#include "Inventory/RPG01_InventoryItem.h"
#include "RPG01_CharacterAttributeSet.h"
#include "Tags/RPG01_GameplayTags.h"

#include "AbilitySystemComponent.h"
#include "RPG01_CharacterActionComponent.h"
#include "RPG01_Character_Base.h"
#include "Data/RPG01_CharacterData_Spellbook.h"

constexpr float FootToUnrealMeter = 0.3048f * 100.f;

URPG01_CharacterSheetComponent::URPG01_CharacterSheetComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void URPG01_CharacterSheetComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = GetOwner<ARPG01_Character_Base>();
	ASC = OwnerCharacter->GetAbilitySystemComponent();
	InventoryComponent = OwnerCharacter->GetCharacterInventoryComponent();
	InventoryComponent->OnItemEquipped.AddDynamic(this, &URPG01_CharacterSheetComponent::OnItemEquipped);

	InitFromCharacterSheet();
}

void URPG01_CharacterSheetComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

#if WITH_EDITOR
void URPG01_CharacterSheetComponent::PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
}
#endif

int32 URPG01_CharacterSheetComponent::GetHP() const
{
	bool bDummy;
	const float Value = ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetHPAttribute(), bDummy);

	return FMath::RoundHalfFromZero(Value);
}

int32 URPG01_CharacterSheetComponent::GetMaxHP() const
{
	bool bDummy;
	const float Value = ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetMaxHPAttribute(), bDummy);

	return FMath::RoundHalfFromZero(Value);
}

int32 URPG01_CharacterSheetComponent::GetSkillModifier(const FGameplayTag SkillTag) const
{
	bool bFound = false;
	const float Value = ASC->GetGameplayAttributeValue(CharacterSheet.SkillGameplayAttributeMapping[SkillTag], bFound);
	const int32 RoundedValue = FMath::RoundHalfFromZero(Value);
	return RoundedValue;
}

int32 URPG01_CharacterSheetComponent::GetSavingThrowModifier(const FGameplayTag SavingThrowTag) const
{
	bool bFound = false;
	const float Value = ASC->GetGameplayAttributeValue(CharacterSheet.SkillGameplayAttributeMapping[SavingThrowTag], bFound);
	const int32 RoundedValue = FMath::RoundHalfFromZero(Value);
	return RoundedValue;
}

int32 URPG01_CharacterSheetComponent::GetArmorClass() const
{
	bool bFound = false;
	const float Value = ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetArmorClassAttribute(), bFound);
	const int32 RoundedValue = FMath::RoundHalfFromZero(Value);
	return RoundedValue;
}

int32 URPG01_CharacterSheetComponent::GetSpellAttackAttributeModifier() const
{
	if (!CharacterSheet.Class)
	{
		return 0;
	}
	
	if (!CharacterSheet.Class->SpellAttackAttribute.IsValid())
	{
		return 0;
	}

	return GetAttributeModifier(CharacterSheet.Class->SpellAttackAttribute);
}

void URPG01_CharacterSheetComponent::OnItemEquipped(const FGameplayTag ItemSlotTag, URPG01_InventoryItemInstance* Item)
{
	if (ItemSlotTag == RPG01::ITEM::SLOT::Armor)
	{
		RefreshArmorClassEffect();
	}
}

void URPG01_CharacterSheetComponent::InitFromCharacterSheet()
{
	if (!ensure(CharacterSheet.IsValidCharacterSheet()))
	{
		return;
	}

	const int32 Strength = CharacterSheet.GetAttributeBoostCount(RPG01::ATTRIBUTE::Strength);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetStrengthAttribute(), EGameplayModOp::Override, Strength);

	const int32 Dexterity = CharacterSheet.GetAttributeBoostCount(RPG01::ATTRIBUTE::Dexterity);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetDexterityAttribute(), EGameplayModOp::Override, Dexterity);

	const int32 Constitution = CharacterSheet.GetAttributeBoostCount(RPG01::ATTRIBUTE::Constitution);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetConstitutionAttribute(), EGameplayModOp::Override, Constitution);

	const int32 Intelligence = CharacterSheet.GetAttributeBoostCount(RPG01::ATTRIBUTE::Intelligence);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetIntelligenceAttribute(), EGameplayModOp::Override, Intelligence);

	const int32 Wisdom = CharacterSheet.GetAttributeBoostCount(RPG01::ATTRIBUTE::Wisdom);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetWisdomAttribute(), EGameplayModOp::Override, Wisdom);

	const int32 Charisma = CharacterSheet.GetAttributeBoostCount(RPG01::ATTRIBUTE::Charisma);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetCharismaAttribute(), EGameplayModOp::Override, Charisma);

	const int32 HP = CharacterSheet.Ancestry->BaseHP + CharacterSheet.Class->BaseHP + Constitution;
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetMaxHPAttribute(), EGameplayModOp::Override, HP);
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetHPAttribute(), EGameplayModOp::Override, HP);

	constexpr int32 BaseArmorClass = 10;
	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetArmorClassAttribute(), EGameplayModOp::Override, BaseArmorClass);

	ASC->ApplyModToAttribute(URPG01_CharacterAttributeSet::GetSpeedAttribute(), EGameplayModOp::Override, CharacterSheet.Ancestry->Speed);

	GatherCharacterActionClasses();

	for (int32 Index = 0; Index < DefaultActions.Num(); Index++)
	{
		TObjectPtr<URPG01_CharacterActionDataAsset> ActionData = DefaultActions[Index];
		if (!ActionData)
		{
			continue;
		}

		FGameplayAbilitySpec Spec(ActionData->GrantedAbility, 1, INDEX_NONE, ActionData);
		ASC->GiveAbility(Spec);

		if (Index < 10)
		{
			OwnerCharacter->GetActionBarComponent()->SetAbilityData(ActionData, Index);
		}
	}

	for (TObjectPtr<URPG01_CharacterActionDataAsset> ActionData : ClassActions)
	{
		if (!ActionData)
		{
			continue;
		}

		FGameplayAbilitySpec Spec(ActionData->GrantedAbility, 1, INDEX_NONE, ActionData);
		ASC->GiveAbility(Spec);
	}

	for (TObjectPtr<URPG01_CharacterActionDataAsset> ActionData : SkillActions)
	{
		if (!ActionData)
		{
			continue;
		}

		FGameplayAbilitySpec Spec(ActionData->GrantedAbility, 1, INDEX_NONE, ActionData);
		ASC->GiveAbility(Spec);
	}

	for (TObjectPtr<URPG01_CharacterActionDataAsset> ActionData : SpellActions)
	{
		if (!ActionData)
		{
			continue;
		}

		FGameplayAbilitySpec Spec(ActionData->GrantedAbility, 1, INDEX_NONE, ActionData);
		ASC->GiveAbility(Spec);
	}

	RefreshProficiencyEffect();
	RefreshArmorClassEffect();
}

void URPG01_CharacterSheetComponent::GatherCharacterActionClasses()
{
	TArray<URPG01_CharacterData_Feat*> Feats;
	Feats.Add(CharacterSheet.Ancestry);
	Feats.Append(CharacterSheet.Ancestry->ChildFeats);
	Feats.Add(CharacterSheet.AncestryFeat);
	Feats.Add(CharacterSheet.HeritageFeat);

	Feats.Add(CharacterSheet.Background);
	Feats.Append(CharacterSheet.Background->ChildFeats);

	Feats.Add(CharacterSheet.Class);
	Feats.Append(CharacterSheet.Class->ChildFeats);
	Feats.Append(CharacterSheet.ClassFeats);

	Feats.Append(CharacterSheet.SkillFeats);
	Feats.Append(CharacterSheet.GeneralFeats);

	for (URPG01_CharacterData_Feat* Feat : Feats)
	{
		if (IsValid(Feat->FeatAction))
		{
			ClassActions.Add(Feat->FeatAction);
		}
	}

	if (CharacterSheet.SkillActions)
	{
		for (const TPair<FGameplayTag, FRPG01_SkillData> Pair : CharacterSheet.SkillActions->SkillDataMap)
		{
			const FRPG01_SkillData& SkillData = Pair.Value;
			for (TObjectPtr<URPG01_CharacterActionDataAsset> ActionData : SkillData.UntrainedActions)
			{
				SkillActions.Add(ActionData);
			}

			for (TObjectPtr<URPG01_CharacterActionDataAsset> ActionData : SkillData.TrainedActions)
			{
				SkillActions.Add(ActionData);
			}
		}
	}

	if (CharacterSheet.DefaultActionList)
	{
		for (URPG01_CharacterActionDataAsset* ActionData : CharacterSheet.DefaultActionList->Actions)
		{
			DefaultActions.Add(ActionData);
		}
	}

	for (int32 Index = 0; Index < 10; Index++)
	{
		const TArray<URPG01_CharacterSpellActionDataAsset*>& PreparedSpells = Spellbook->GetPreparedSpells(Index);
		for (URPG01_CharacterSpellActionDataAsset* SpellAction : PreparedSpells)
		{
			SpellActions.Add(SpellAction);
		}
	}
}

void URPG01_CharacterSheetComponent::RefreshProficiencyEffect()
{
	ASC->RemoveActiveGameplayEffect(ProficiencyEffectHandle);
	ProficiencyEffectHandle.Invalidate();

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(ProficiencyEffectClass, 1.f, ASC->MakeEffectContext());

	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Acrobatics,	CalculateSkillModifier(RPG01::SKILL::Acrobatics));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Arcana,		CalculateSkillModifier(RPG01::SKILL::Arcana));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Athletics,	CalculateSkillModifier(RPG01::SKILL::Athletics));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Crafting,		CalculateSkillModifier(RPG01::SKILL::Crafting));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Deception,	CalculateSkillModifier(RPG01::SKILL::Deception));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Diplomacy,	CalculateSkillModifier(RPG01::SKILL::Diplomacy));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Intimidation,	CalculateSkillModifier(RPG01::SKILL::Intimidation));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Medicine,		CalculateSkillModifier(RPG01::SKILL::Medicine));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Nature,		CalculateSkillModifier(RPG01::SKILL::Nature));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Occultism,	CalculateSkillModifier(RPG01::SKILL::Occultism));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Perception,	CalculateSkillModifier(RPG01::SKILL::Perception));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Performance,	CalculateSkillModifier(RPG01::SKILL::Performance));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Religion,		CalculateSkillModifier(RPG01::SKILL::Religion));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Society,		CalculateSkillModifier(RPG01::SKILL::Society));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Stealth,		CalculateSkillModifier(RPG01::SKILL::Stealth));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Survival,		CalculateSkillModifier(RPG01::SKILL::Survival));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Thievery,		CalculateSkillModifier(RPG01::SKILL::Thievery));

	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Fortitude,	CalculateSavingThrowModifier(RPG01::SAVINGTHROW::Fortitude));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Reflex,		CalculateSavingThrowModifier(RPG01::SAVINGTHROW::Reflex));
	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_Will,			CalculateSavingThrowModifier(RPG01::SAVINGTHROW::Will));

	ProficiencyEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
}

void URPG01_CharacterSheetComponent::RefreshArmorClassEffect()
{
	ASC->RemoveActiveGameplayEffect(ArmorClassEffectHandle);
	ArmorClassEffectHandle.Invalidate();

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(ArmorClassEffectClass, 1.f, ASC->MakeEffectContext());

	SpecHandle.Data->SetSetByCallerMagnitude(RPG01::EFFECT::Magnitude_ArmorClass, CalculateArmorClassModifier());

	ArmorClassEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
}

int32 URPG01_CharacterSheetComponent::ConvertProficiencyTagToMagnitude(const FGameplayTag ProficiencyTag) const
{
	if (ProficiencyTag == RPG01::PROFICIENCY::Rank_Trained)
	{
		return 2;
	}
	else if (ProficiencyTag == RPG01::PROFICIENCY::Rank_Expert)
	{
		return 4;
	}
	else if (ProficiencyTag == RPG01::PROFICIENCY::Rank_Master)
	{
		return 6;
	}
	else if (ProficiencyTag == RPG01::PROFICIENCY::Rank_Legendary)
	{
		return 8;
	}

	// Untrained
	return 0;
}

FGameplayAttribute URPG01_CharacterSheetComponent::ConvertAttributeTagToAttribute(const FGameplayTag AttributeTag) const
{
	if (AttributeTag == RPG01::ATTRIBUTE::Strength)
	{
		return URPG01_CharacterAttributeSet::GetStrengthAttribute();
	}
	else if (AttributeTag == RPG01::ATTRIBUTE::Dexterity)
	{
		return URPG01_CharacterAttributeSet::GetDexterityAttribute();
	}
	else if (AttributeTag == RPG01::ATTRIBUTE::Constitution)
	{
		return URPG01_CharacterAttributeSet::GetConstitutionAttribute();
	}
	else if (AttributeTag == RPG01::ATTRIBUTE::Intelligence)
	{
		return URPG01_CharacterAttributeSet::GetIntelligenceAttribute();
	}
	else if (AttributeTag == RPG01::ATTRIBUTE::Wisdom)
	{
		return URPG01_CharacterAttributeSet::GetWisdomAttribute();
	}
	else if (AttributeTag == RPG01::ATTRIBUTE::Charisma)
	{
		return URPG01_CharacterAttributeSet::GetCharismaAttribute();
	}

	return FGameplayAttribute();
}

FGameplayTag URPG01_CharacterSheetComponent::ConvertSavingThrowToAttribute(const FGameplayTag SavingThrowTag) const
{
	if (SavingThrowTag == RPG01::SAVINGTHROW::Fortitude)
	{
		return RPG01::ATTRIBUTE::Constitution;
	}
	else if (SavingThrowTag == RPG01::SAVINGTHROW::Reflex)
	{
		return RPG01::ATTRIBUTE::Dexterity;
	}
	else if (SavingThrowTag == RPG01::SAVINGTHROW::Will)
	{
		return RPG01::ATTRIBUTE::Wisdom;
	}

	return RPG01::Invalid;
}

int32 URPG01_CharacterSheetComponent::CalculateSkillModifier(const FGameplayTag SkillTag) const
{
	if (!ensure(SkillTag.IsValid()))
	{
		return -1;
	}

	const FGameplayTag SkillAttribute = CharacterSheet.SkillAttributeMapping[SkillTag];
	const int32 AttributeModifier = GetAttributeModifier(SkillAttribute);

	const FGameplayTag* Ptr = CharacterSheet.SkillTraining.Find(SkillTag);
	if (!Ptr || *Ptr == RPG01::PROFICIENCY::Rank_Untrained)
	{
		return AttributeModifier;
	}

	const int32 TrainingModifier = ConvertProficiencyTagToMagnitude(*Ptr);

	return CharacterSheet.Level + TrainingModifier + AttributeModifier;
}

int32 URPG01_CharacterSheetComponent::CalculateSavingThrowModifier(const FGameplayTag SavingThrowTag) const
{
	const FGameplayTag SavingThrowAttributeTag = ConvertSavingThrowToAttribute(SavingThrowTag);
	const int32 AttributeModifier = GetAttributeModifier(SavingThrowAttributeTag);

	const FGameplayTag* Ptr = CharacterSheet.SavingThrowTraining.Find(SavingThrowTag);
	if (!Ptr || *Ptr == RPG01::PROFICIENCY::Rank_Untrained)
	{
		return AttributeModifier;
	}

	const int32 TrainingModifier = ConvertProficiencyTagToMagnitude(*Ptr);

	return CharacterSheet.Level + TrainingModifier + AttributeModifier;
}

int32 URPG01_CharacterSheetComponent::CalculateArmorClassModifier() const
{
	const int32 DexterityModifier = GetAttributeModifier(RPG01::ATTRIBUTE::Dexterity);

	int32 ArmorDexterityCap = MAX_int32; // default unarmored has no dex cap
	FGameplayTag ArmorProficiencyTag = RPG01::PROFICIENCY::Armor_Unarmored;

	int32 ArmorClassItemBonus = 0;
	URPG01_InventoryItemInstance* ArmorItem = InventoryComponent->GetEquippedItem(RPG01::ITEM::SLOT::Armor);
	if (ArmorItem)
	{
		URPG01_InventoryItem_ArmorDataAsset* ArmorData = ArmorItem->GetArmorItemData();
		if (ArmorData)
		{
			ArmorDexterityCap = ArmorData->ArmorClassDexterityCap;
			ArmorProficiencyTag = ArmorData->ProficiencyTag;
			ArmorClassItemBonus = ArmorData->ArmorClassBonus;
		}
	}
	const int32 ArmorFromDexterity = FMath::Min(DexterityModifier, ArmorDexterityCap);
	const int32 ArmorFromProficiency = GetProficiencyModifier(ArmorProficiencyTag);

	return ArmorFromDexterity + ArmorFromProficiency + ArmorClassItemBonus;
}

int32 URPG01_CharacterSheetComponent::GetAttributeModifier(const FGameplayTag AttributeTag) const
{
	bool bFound = false;
	const FGameplayAttribute GameplayAttribute = ConvertAttributeTagToAttribute(AttributeTag);

	const float Value = ASC->GetGameplayAttributeValue(GameplayAttribute, bFound);
	if (!bFound)
	{
		return 0;
	}

	const int32 RoundedValue = FMath::RoundHalfFromZero(Value);

	return RoundedValue;
}

int32 URPG01_CharacterSheetComponent::GetProficiencyModifier(const FGameplayTag ProficiencyTag) const
{
	if (!ensure(CharacterSheet.ProficiencyTraining.Contains(ProficiencyTag)))
	{
		return -1;
	}

	const FGameplayTag ProficiencyRankTag = CharacterSheet.ProficiencyTraining[ProficiencyTag];
	int32 ProficiencyModifier = ConvertProficiencyTagToMagnitude(ProficiencyRankTag);
	if (ProficiencyModifier > 0)
	{
		ProficiencyModifier += CharacterSheet.Level;
	}

	return ProficiencyModifier;
}

int32 URPG01_CharacterSheetComponent::GetSpeedInFoot() const
{
	bool bFound = false;
	const float Value = ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetSpeedAttribute(), bFound);

	const int32 RoundedValue = FMath::RoundHalfFromZero(Value);

	return RoundedValue;
}

float URPG01_CharacterSheetComponent::GetSpeedInMeters() const
{
	return GetSpeedInFoot() * FootToUnrealMeter;
}

int32 URPG01_CharacterSheetComponent::GetInitiative() const
{
	bool bDummy;
	return ASC->GetGameplayAttributeValue(URPG01_CharacterAttributeSet::GetInitiativeAttribute(), bDummy);
}

int32 URPG01_CharacterSheetComponent::GetMeleeRangeInFoot() const
{
	switch (CharacterSheet.Ancestry->CharacterSize)
	{
	case ERPG01_CharacterSize::Tiny:
		return 0;
	case ERPG01_CharacterSize::Small:
	case ERPG01_CharacterSize::Medium:
		return 5;
	case ERPG01_CharacterSize::Large:
		return 10;
	case ERPG01_CharacterSize::Huge:
		return 15;
	case ERPG01_CharacterSize::Gargantuan:
		return 20;
	default:
		return 0;
	}
}

float URPG01_CharacterSheetComponent::GetMeleeRangeInMeters() const
{
	return GetMeleeRangeInFoot() * FootToUnrealMeter;
}

void URPG01_CharacterSheetComponent::SetInitiative(const int32 NewInitiative)
{
	ASC->ApplyModToAttributeUnsafe(URPG01_CharacterAttributeSet::GetInitiativeAttribute(), EGameplayModOp::Override, NewInitiative);
}

const TArray<URPG01_CharacterActionDataAsset*>& URPG01_CharacterSheetComponent::GetDefaultCharacterActions() const
{
	return DefaultActions;
}

const TArray<URPG01_CharacterActionDataAsset*>& URPG01_CharacterSheetComponent::GetClassCharacterActions() const
{
	return ClassActions;
}

const TArray<URPG01_CharacterActionDataAsset*>& URPG01_CharacterSheetComponent::GetSkillCharacterActions() const
{
	return SkillActions;
}

const TArray<URPG01_CharacterSpellActionDataAsset*>& URPG01_CharacterSheetComponent::GetSpellCharacterActions() const
{
	return SpellActions;
}
