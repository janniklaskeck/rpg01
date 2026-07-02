// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"

#include "Ability/RPG01_GameplayAbility_Base.h"
#include "Core/Subsystem/RPG01_SelectionSubsystem.h"

#include "RPG01_GameplayAbility_CharacterAction.generated.h"

class URPG01_CharacterActionDataAsset;
struct FRPG01_DiceRollParams;
class URPG01_DiceRollSubsystem;
class URPG01_CharacterSheetComponent;
class URPG01_AbilitySystemComponent;



UCLASS()
class RPG01_API URPG01_GameplayAbility_CharacterAction : public URPG01_GameplayAbility_Base
{
	GENERATED_BODY()
public:

	URPG01_GameplayAbility_CharacterAction();

	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags,
		const FGameplayTagContainer* TargetTags,
		OUT FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	virtual bool CommitAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		OUT FGameplayTagContainer* OptionalRelevantTags) override;

	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags) const override;

public:

	UFUNCTION(BlueprintPure)
	URPG01_CharacterActionDataAsset* GetCharacterActionData() const;

	UFUNCTION(BlueprintPure)
	AAIController* GetAIController() const;

protected:

	UFUNCTION(BlueprintPure)
	int32 GetRemainingActions() const;

	UFUNCTION(BlueprintPure)
	int32 GetRemainingReactions() const;

	void ResetRemainingMovement();

	void SetCameraFollowCharacter(const bool bFollowCharacter);

protected:

	UFUNCTION(BlueprintNativeEvent)
	void OnSelectionCompleted(const FHitResult& SelectionHitResult, const bool bInRange);

	UFUNCTION(BlueprintNativeEvent)
	void OnDiceRollCompleted(const FRPG01_DiceRollParams& Params);

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Selection")
	bool bSetSelectionState = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Selection")
	ERPG01_SelectionState AbilitySelectionState = ERPG01_SelectionState::Default;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Selection")
	float AbilitySelectionRange = -1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Selection")
	bool bVisualizeSelectionRange = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Selection")
	bool bDoSelectionAttitudeCheck = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|Selection")
	TEnumAsByte<ETeamAttitude::Type> RequiredSelectionAttitude = ETeamAttitude::Friendly;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	bool bResetRemainingMovementOnCommit = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	bool bFollowCharacterWhileActive = false;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|DiceRoll")
	bool bBindToDiceRollEvents = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01|DiceRoll")
	bool bEndAbilityAfterDiceRoll = true;

protected:

	UPROPERTY(Transient)
	TObjectPtr<URPG01_AbilitySystemComponent> ASC;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_CharacterSheetComponent> SheetComponent;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_SelectionSubsystem> SelectionSubsystem;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_DiceRollSubsystem> DiceRollSubsystem;

	UPROPERTY(Transient)
	TObjectPtr<URPG01_CharacterActionDataAsset> CharacterAction;
};
