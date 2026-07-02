// Copyright (c), 2026, Jan-Niklas Keck

#pragma once

#include "Interaction/RPG01_SelectionInterface.h"
#include "RPG01_CharacterTypes.h"

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "GenericTeamAgentInterface.h"
#include "AbilitySystemInterface.h"
#include "GameplayAbilitySpecHandle.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "../../../../Plugins/Runtime/GameplayAbilities/Source/GameplayAbilities/Public/GameplayEffectTypes.h"

#include "RPG01_Character_Base.generated.h"

class USphereComponent;
class URPG01_InteractableComponent;
class UAbilitySystemComponent;
class URPG01_GameplayAbility_Base;
struct FAbilityEndedData;
class URPG01_CharacterAttributeSet;
class URPG01_CharacterSheetComponent;
class URPG01_CharacterActionDataAsset;
class URPG01_AbilitySystemComponent;
class UDecalComponent;
class UWidgetComponent;
class URPG01_Widget3D_Character;
class URPG01_CharacterData_Animations;
class UNavModifierComponent;
class URPG01_AIBehavior_ProfileDataAsset;
class ARPG01_AIController;
class URPG01_CharacterFormationComponent;

UCLASS()
class RPG01_API ARPG01_Character_Base : 
	public ACharacter,
	public IAbilitySystemInterface,
	public IGenericTeamAgentInterface, 
	public IRPG01_SelectionInterface
{
	GENERATED_BODY()

public:

	ARPG01_Character_Base();

	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;

public:

	bool ActivateCharacterActionAbility(URPG01_CharacterActionDataAsset* ActionData);

	bool CancelActiveActionAbility();

public:

	// IAbilitySystemInterface
	UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	// ~IAbilitySystemInterface

	URPG01_AbilitySystemComponent* GetRPGAbilitySystemComponent() const;

	// IGenericTeamAgentInterface
	void SetGenericTeamId(const FGenericTeamId& TeamID) override;

	FGenericTeamId GetGenericTeamId() const override;
	//~IGenericTeamAgentInterface

	UFUNCTION(BlueprintPure, Category = "RPG01")
	ERPG01_Faction GetFaction() const;

	UFUNCTION(BlueprintPure, Category = "RPG01")
	int32 GetGroupID() const;

	UFUNCTION(BlueprintPure, Category = "RPG01")
	bool IsPlayerCharacter() const;

	// IRPG01_SelectionInterface
	void SetActorHighlighted(const bool bEnableHighlight) override;

	UFUNCTION(BlueprintPure, Category = "RPG01")
	bool IsActorHighlighted() const override;

	void SetActorSelected(const bool bEnableSelection) override;

	UFUNCTION(BlueprintPure, Category = "RPG01")
	bool IsActorSelected() const override;
	// ~IRPG01_SelectionInterface

	UFUNCTION(BlueprintPure)
	URPG01_CharacterFormationComponent* GetFormationComponent() const;

	URPG01_CharacterData_Animations* GetCharacterAnimations() const
	{
		return CharacterAnimations;
	}

	UFUNCTION(BlueprintPure, Category = "RPG01")
	bool IsAlive() const;

protected:

	void OnHPChanged(const FOnAttributeChangeData& ChangeData);

	UFUNCTION()
	void OnDeath();

	UFUNCTION()
	void OnRevived();

public:

	UFUNCTION(BlueprintPure, Category = "RPG01")
	bool IsInEncounter() const;

protected:

	void OnEncounterStarted(const FGameplayEventData* EventData);

	void OnEncounterEnded(const FGameplayEventData* EventData);

	void OnEncounterTurnStarted(const FGameplayEventData* EventData);

	void OnEncounterTurnEnded(const FGameplayEventData* EventData);

	void OnEncounterCharacterAdded(const FGameplayEventData* EventData);

	void OnEncounterCharacterRemoved(const FGameplayEventData* EventData);

public:

	UFUNCTION(BlueprintPure, Category = "RPG01|Components")
	URPG01_CharacterSheetComponent* GetCharacterSheetComponent() const;

	UFUNCTION(BlueprintPure, Category = "RPG01|Components")
	URPG01_InventoryComponent_Character* GetCharacterInventoryComponent() const;

	UFUNCTION(BlueprintPure, Category = "RPG01|Components")
	URPG01_CharacterActionComponent* GetActionBarComponent() const;

	UDecalComponent* GetSelectionDecalComponent() const;

	URPG01_Widget3D_Character* GetCharacterWidget() const;

protected:

	virtual void OnAbilityEnded(const FAbilityEndedData& Data);

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterMoveCompletedDelegate, ARPG01_Character_Base*, Unit);

	UPROPERTY(BlueprintAssignable)
	FOnCharacterMoveCompletedDelegate OnMoveCompleted;

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEncounterEventDelegate);

	UPROPERTY(BlueprintAssignable)
	FEncounterEventDelegate OnEncounterStartedEvent;

	UPROPERTY(BlueprintAssignable)
	FEncounterEventDelegate OnEncounterEndedEvent;

	UPROPERTY(BlueprintAssignable)
	FEncounterEventDelegate OnEncounterTurnStartedEvent;

	UPROPERTY(BlueprintAssignable)
	FEncounterEventDelegate OnEncounterTurnEndedEvent;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<USphereComponent> InteractionRange;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<URPG01_InteractableComponent> InteractableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<URPG01_AbilitySystemComponent> ASC;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<URPG01_CharacterSheetComponent> CharacterSheetComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<URPG01_InventoryComponent_Character> CharacterInventoryComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<URPG01_CharacterActionComponent> ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<UDecalComponent> SelectionDecalComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<UWidgetComponent> WidgetComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<UNavModifierComponent> NavModifierComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Components")
	TObjectPtr<URPG01_CharacterFormationComponent> FormationComponent;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Faction")
	ERPG01_Faction StartingFaction = ERPG01_Faction::NoFaction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG01|Faction")
	int32 GroupID = -1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Effect")
	TSubclassOf<UGameplayEffect> TurnStartEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Ability")
	TArray<TSubclassOf<URPG01_GameplayAbility_Base>> DefaultAbilities;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Animation")
	TObjectPtr<URPG01_CharacterData_Animations> CharacterAnimations;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TObjectPtr<UTexture2D> CharacterPortrait;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|AI")
	TObjectPtr<URPG01_AIBehavior_ProfileDataAsset> AIBehaviorProfile;

protected:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_AIController> AIController;

	UPROPERTY(Transient)
	FGameplayAbilitySpecHandle ActiveActionAbilityHandle;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_CharacterAttributeSet> CharacterAttributeSet;

private:

	FGenericTeamId TeamId;

	bool bIsInEncounter = false;

};
