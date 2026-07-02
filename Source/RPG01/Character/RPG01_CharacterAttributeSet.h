// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "RPG01_CharacterAttributeSet.generated.h"

UCLASS()
class RPG01_API URPG01_CharacterAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

public:

	UPROPERTY(BlueprintReadOnly, Category = "RPG01")
	FGameplayAttributeData Damage;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Damage);

	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_HP)
	FGameplayAttributeData HP;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, HP);

	UFUNCTION()
	virtual void OnRep_HP(const FGameplayAttributeData& OldHP);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_MaxHP)
	FGameplayAttributeData MaxHP;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, MaxHP);

	UFUNCTION()
	virtual void OnRep_MaxHP(const FGameplayAttributeData& OldMaxHP);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_TempHP)
	FGameplayAttributeData TempHP;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, TempHP);

	UFUNCTION()
	virtual void OnRep_TempHP(const FGameplayAttributeData& OldTempHP);
	
	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_HeroPoints)
	FGameplayAttributeData HeroPoints;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, HeroPoints);

	UFUNCTION()
	virtual void OnRep_HeroPoints(const FGameplayAttributeData& OldHeroPoints);

	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Actions)
	FGameplayAttributeData Actions;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Actions);

	UFUNCTION()
	virtual void OnRep_Actions(const FGameplayAttributeData& OldAction);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Reactions)
	FGameplayAttributeData Reactions;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Reactions);

	UFUNCTION()
	virtual void OnRep_Reactions(const FGameplayAttributeData& OldReactions);

	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_ArmorClass)
	FGameplayAttributeData ArmorClass;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, ArmorClass);

	UFUNCTION()
	virtual void OnRep_ArmorClass(const FGameplayAttributeData& OldArmorClass);

	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Speed)
	FGameplayAttributeData Speed;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Speed);

	UFUNCTION()
	virtual void OnRep_Speed(const FGameplayAttributeData& OldSpeed);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_RemainingMovement)
	FGameplayAttributeData RemainingMovement;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, RemainingMovement);

	UFUNCTION()
	virtual void OnRep_RemainingMovement(const FGameplayAttributeData& OldRemainingMovement);

	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Strength)
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Strength);

	UFUNCTION()
	virtual void OnRep_Strength(const FGameplayAttributeData& OldStrength);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Dexterity)
	FGameplayAttributeData Dexterity;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Dexterity);

	UFUNCTION()
	virtual void OnRep_Dexterity(const FGameplayAttributeData& OldDexterity);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Constitution)
	FGameplayAttributeData Constitution;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Constitution);

	UFUNCTION()
	virtual void OnRep_Constitution(const FGameplayAttributeData& OldConstitution);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Intelligence)
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Intelligence);

	UFUNCTION()
	virtual void OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Wisdom)
	FGameplayAttributeData Wisdom;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Wisdom);

	UFUNCTION()
	virtual void OnRep_Wisdom(const FGameplayAttributeData& OldWisdom);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Charisma)
	FGameplayAttributeData Charisma;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Charisma);

	UFUNCTION()
	virtual void OnRep_Charisma(const FGameplayAttributeData& OldCharisma);

	//////////////////////////////////////////////////////////////////////////
	
	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Acrobatics)
	FGameplayAttributeData Acrobatics;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Acrobatics);
	
	UFUNCTION()
	virtual void OnRep_Acrobatics(const FGameplayAttributeData& OldAcrobatics);
	
	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Arcana)
	FGameplayAttributeData Arcana;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Arcana);
	
	UFUNCTION()
	virtual void OnRep_Arcana(const FGameplayAttributeData& OldArcana);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Athletics)
	FGameplayAttributeData Athletics;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Athletics);
	
	UFUNCTION()
	virtual void OnRep_Athletics(const FGameplayAttributeData& OldAthletics);
	
	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Crafting)
	FGameplayAttributeData Crafting;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Crafting);
	
	UFUNCTION()
	virtual void OnRep_Crafting(const FGameplayAttributeData& OldCrafting);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Deception)
	FGameplayAttributeData Deception;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Deception);
	
	UFUNCTION()
	virtual void OnRep_Deception(const FGameplayAttributeData& OldDeception);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Diplomacy)
	FGameplayAttributeData Diplomacy;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Diplomacy);
	
	UFUNCTION()
	virtual void OnRep_Diplomacy(const FGameplayAttributeData& OldDiplomacy);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Intimidation)
	FGameplayAttributeData Intimidation;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Intimidation);
	
	UFUNCTION()
	virtual void OnRep_Intimidation(const FGameplayAttributeData& OldIntimidation);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Medicine)
	FGameplayAttributeData Medicine;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Medicine);
	
	UFUNCTION()
	virtual void OnRep_Medicine(const FGameplayAttributeData& OldMedicine);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Nature)
	FGameplayAttributeData Nature;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Nature);
	
	UFUNCTION()
	virtual void OnRep_Nature(const FGameplayAttributeData& OldNature);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Occultism)
	FGameplayAttributeData Occultism;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Occultism);
	
	UFUNCTION()
	virtual void OnRep_Occultism(const FGameplayAttributeData& OldOccultism);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Perception)
	FGameplayAttributeData Perception;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Perception);
	
	UFUNCTION()
	virtual void OnRep_Perception(const FGameplayAttributeData& OldPerception);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Performance)
	FGameplayAttributeData Performance;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Performance);
	
	UFUNCTION()
	virtual void OnRep_Performance(const FGameplayAttributeData& OldPerformance);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Religion)
	FGameplayAttributeData Religion;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Religion);
	
	UFUNCTION()
	virtual void OnRep_Religion(const FGameplayAttributeData& OldReligion);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Society)
	FGameplayAttributeData Society;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Society);
	
	UFUNCTION()
	virtual void OnRep_Society(const FGameplayAttributeData& OldSociety);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Stealth)
	FGameplayAttributeData Stealth;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Stealth);
	
	UFUNCTION()
	virtual void OnRep_Stealth(const FGameplayAttributeData& OldStealth);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Survival)
	FGameplayAttributeData Survival;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Survival);
	
	UFUNCTION()
	virtual void OnRep_Survival(const FGameplayAttributeData& OldSurvival);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Thievery)
	FGameplayAttributeData Thievery;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Thievery);
	
	UFUNCTION()
	virtual void OnRep_Thievery(const FGameplayAttributeData& OldThievery);

//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Fortitude)
	FGameplayAttributeData Fortitude;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Fortitude);
	
	UFUNCTION()
	virtual void OnRep_Fortitude(const FGameplayAttributeData& OldFortitude);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Reflex)
	FGameplayAttributeData Reflex;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Reflex);
	
	UFUNCTION()
	virtual void OnRep_Reflex(const FGameplayAttributeData& OldReflex);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Will)
	FGameplayAttributeData Will;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Will);
	
	UFUNCTION()
	virtual void OnRep_Will(const FGameplayAttributeData& OldWill);

	//////////////////////////////////////////////////////////////////////////

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_Initiative)
	FGameplayAttributeData Initiative;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, Initiative);
	
	UFUNCTION()
	virtual void OnRep_Initiative(const FGameplayAttributeData& OldInitiative);

	UPROPERTY(BlueprintReadOnly, Category = "RPG01", ReplicatedUsing = OnRep_ClassDC)
	FGameplayAttributeData ClassDC;
	ATTRIBUTE_ACCESSORS_BASIC(URPG01_CharacterAttributeSet, ClassDC);
	
	UFUNCTION()
	virtual void OnRep_ClassDC(const FGameplayAttributeData& OldClassDC);

	//////////////////////////////////////////////////////////////////////////
};
