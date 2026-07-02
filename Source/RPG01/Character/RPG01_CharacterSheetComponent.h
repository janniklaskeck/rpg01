// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ActiveGameplayEffectHandle.h"
#include "AttributeSet.h"

#include "Character/Data/RPG01_CharacterData_Types.h"

#include "RPG01_CharacterSheetComponent.generated.h"

class UAbilitySystemComponent;
class URPG01_GameplayAbility_CharacterAction;
class UGameplayEffect;
class URPG01_ItemInstance;
class URPG01_InventoryComponent_Character;
class URPG01_InventoryItemInstance;
class ARPG01_Character_Base;
class URPG01_CharacterData_Spellbook;
class URPG01_CharacterSpellActionDataAsset;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_CharacterSheetComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URPG01_CharacterSheetComponent();

protected:

	virtual void BeginPlay() override;

public:

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

#if WITH_EDITOR

	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;

#endif

	UFUNCTION(BlueprintPure)
	int32 GetHP() const;

	UFUNCTION(BlueprintPure)
	int32 GetMaxHP() const;

	UFUNCTION(BlueprintPure)
	int32 GetSkillModifier(const FGameplayTag Skill) const;

	UFUNCTION(BlueprintPure)
	int32 GetSavingThrowModifier(const FGameplayTag SavingThrow) const;

	UFUNCTION(BlueprintPure)
	int32 GetArmorClass() const;

	UFUNCTION(BlueprintPure)
	int32 GetSpellAttackAttributeModifier() const;

	UFUNCTION(BlueprintPure)
	int32 GetAttributeModifier(const FGameplayTag Attribute) const;

	UFUNCTION(BlueprintPure)
	int32 GetProficiencyModifier(const FGameplayTag ProficiencyTag) const;

	UFUNCTION(BlueprintPure)
	int32 GetSpeedInFoot() const;

	UFUNCTION(BlueprintPure)
	float GetSpeedInMeters() const;

	UFUNCTION(BlueprintPure)
	int32 GetInitiative() const;

	UFUNCTION(BlueprintPure)
	int32 GetMeleeRangeInFoot() const;

	UFUNCTION(BlueprintPure)
	float GetMeleeRangeInMeters() const;

public:

	UFUNCTION(BlueprintCallable)
	const TArray<URPG01_CharacterActionDataAsset*>& GetDefaultCharacterActions() const;

	UFUNCTION(BlueprintCallable)
	const TArray<URPG01_CharacterActionDataAsset*>& GetClassCharacterActions() const;

	UFUNCTION(BlueprintCallable)
	const TArray<URPG01_CharacterActionDataAsset*>& GetSkillCharacterActions() const;

	UFUNCTION(BlueprintCallable)
	const TArray<URPG01_CharacterSpellActionDataAsset*>& GetSpellCharacterActions() const;

public:

	void SetInitiative(const int32 NewInitiative);

private:

	UFUNCTION()
	void OnItemEquipped(const FGameplayTag ItemSlotTag, URPG01_InventoryItemInstance* Item);

private:

	void InitFromCharacterSheet();

	void GatherCharacterActionClasses();

	void RefreshProficiencyEffect();

	void RefreshArmorClassEffect();

	int32 ConvertProficiencyTagToMagnitude(const FGameplayTag ProficiencyTag) const;

	FGameplayAttribute ConvertAttributeTagToAttribute(const FGameplayTag AttributeTag) const;

	FGameplayTag ConvertSavingThrowToAttribute(const FGameplayTag SavingThrowTag) const;

	int32 CalculateSkillModifier(const FGameplayTag SkillTag) const;

	int32 CalculateSavingThrowModifier(const FGameplayTag SavingThrowTag) const;

	int32 CalculateArmorClassModifier() const;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	FRPG01_CharacterSheet CharacterSheet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TSubclassOf<UGameplayEffect> ProficiencyEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TSubclassOf<UGameplayEffect> ArmorClassEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category = "RPG01")
	TObjectPtr<URPG01_CharacterData_Spellbook> Spellbook;

private:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> OwnerCharacter;

	UPROPERTY(Transient)
	TObjectPtr<UAbilitySystemComponent> ASC;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_InventoryComponent_Character> InventoryComponent;

	UPROPERTY(Transient)
	TArray<TObjectPtr<URPG01_CharacterActionDataAsset>> DefaultActions;

	UPROPERTY(Transient)
	TArray<TObjectPtr<URPG01_CharacterActionDataAsset>> ClassActions;

	UPROPERTY(Transient)
	TArray<TObjectPtr<URPG01_CharacterActionDataAsset>> SkillActions;

	UPROPERTY(Transient)
	TArray<TObjectPtr<URPG01_CharacterSpellActionDataAsset>> SpellActions;

	UPROPERTY(Transient)
	FActiveGameplayEffectHandle ProficiencyEffectHandle;

	UPROPERTY(Transient)
	FActiveGameplayEffectHandle ArmorClassEffectHandle;

};
