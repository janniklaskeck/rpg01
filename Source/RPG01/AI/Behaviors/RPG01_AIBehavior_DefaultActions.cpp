// Copyright (c), 2026, Jan-Niklas Keck

#include "RPG01_AIBehavior_DefaultActions.h"

#include "Ability/Actions/RPG01_CharacterAction_Strike.h"
#include "Ability/RPG01_AbilitySystemComponent.h"
#include "AI/RPG01_AIBehaviorComponent.h"
#include "AI/RPG01_AIController.h"
#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Core/RPG01_EncounterComponent.h"
#include "Inventory/RPG01_InventoryComponent_Character.h"
#include "Inventory/RPG01_InventoryItem.h"
#include "Tags/RPG01_GameplayTags.h"
#include "Util/RPG01_GameplayStatics.h"

#include "Abilities/GameplayAbilityTypes.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "NavigationSystem.h"
#include "Ability/Actions/RPG01_CharacterAction_Stride.h"
#include "Curves/CurveFloat.h"
#include "Util/RPG01_NavigationStatics.h"

#pragma region EndTurn

URPG01_AIBehavior_EndTurn::URPG01_AIBehavior_EndTurn()
{
}

float URPG01_AIBehavior_EndTurn::CalculateScore()
{
	return 0.f;
}

void URPG01_AIBehavior_EndTurn::Execute()
{
	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(BehaviorComponent);
	EncounterComponent->EndTurn();

	FinishExecute(true);
}

#pragma endregion EndTurn


#pragma region StrideAndStrikeTarget

float URPG01_AIBehavior_StrideAndStrikeTarget::CalculateScore()
{
	if (!WeaponSlotTag.IsValid())
	{
		return -1.f;
	}

	ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter();

	const int32 RemainingActions = ControlledCharacter->GetRPGAbilitySystemComponent()->GetRemainingActionCount();
	if (RemainingActions == 0)
	{
		return -1.f;
	}

	bHasToMove = false;
	TargetCharacter = nullptr;

	// Get highest prio target
	// check distance based on weapon range and move speed
	// calc action cost

	URPG01_InventoryItemInstance* EquippedWeapon = ControlledCharacter->GetCharacterInventoryComponent()->GetEquippedItem(WeaponSlotTag);

	const float WeaponRange = EquippedWeapon->GetWeaponItemData()->Range;
	const float StrideSpeed = ControlledCharacter->GetCharacterSheetComponent()->GetSpeedInMeters();
	const float RemainingSpeed = FMath::Max(0, RemainingActions - 1) * StrideSpeed; // Reserve one action to strike
	
	float LargestModifier = -1.f;

	// TODO get only perceived characters
	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(BehaviorComponent);
	const TArray<ARPG01_Character_Base*> EncounterCharacters = EncounterComponent->GetEncounterCharacters();

	for (ARPG01_Character_Base* Character : EncounterCharacters)
	{
		if (!IsValid(Character) || Character == ControlledCharacter || !Character->IsAlive())
		{
			continue;
		}

		if (FGenericTeamId::GetAttitude(Character, ControlledCharacter) != ETeamAttitude::Hostile)
		{
			continue;
		}

		if (URPG01_GameplayStatics::IsInWeaponRange(this, ControlledCharacter, Character, WeaponSlotTag))
		{
			LargestModifier = 1.f / float(RemainingActions); // TODO need better metric
			TargetCharacter = Character;
			break;
		}

		FVector ClosestFreeLocation = URPG01_GameplayStatics::GetClosestFreeLocationsNextToCharacter(ControlledCharacter, Character);
		if (ClosestFreeLocation.IsNearlyZero())
		{
			continue;
		}

		if (!UNavigationSystemV1::K2_ProjectPointToNavigation(ControlledCharacter, ClosestFreeLocation, ClosestFreeLocation, nullptr, {}))
		{
			continue;
		}

		FAIMoveRequest MoveRequest;
		FNavPathSharedPtr NavPathPtr;
		if (!URPG01_NavigationStatics::FindPathToTargetLocation(AIController, ClosestFreeLocation, MoveRequest, NavPathPtr, RemainingSpeed))
		{
			continue;
		}

		// Closer target => larger modifier
		const float Distance = NavPathPtr ? NavPathPtr->GetLength() : MAX_flt;
		const float DistanceModifier = DistanceModifierCurve->GetFloatValue(RemainingSpeed / Distance);

		UE_VLOG_ARROW(AIController, LogTemp, Warning, ControlledCharacter->GetActorLocation(), Character->GetActorLocation(), FColor::Cyan, TEXT("AIBehavior_StrideAndStrikeTarget: Distance='%f' (Modifier='%f')"), Distance, DistanceModifier);
		UE_VLOG_ARROW(AIController, LogTemp, Warning, ControlledCharacter->GetActorLocation(), Character->GetActorLocation(), FColor::Yellow, TEXT("Distance: %f (%f)"), Distance, DistanceModifier);

		if (FMath::IsNearlyZero(DistanceModifier))
		{
			continue;
		}

		bHasToMove = true;

		// less actions to move to target => larger modifier
		const int32 StrideActionCost = FMath::CeilToInt32(Distance / StrideSpeed);
		const float ActionModifier = ActionModifierCurve ? ActionModifierCurve->GetFloatValue(StrideActionCost / float(RemainingActions)) : -1.f;

		const float TotalModifier = DistanceModifier * ActionModifier;

		if (TotalModifier > LargestModifier)
		{
			LargestModifier = TotalModifier;
			TargetCharacter = Character;
			TargetLocation = ClosestFreeLocation;
		}
	}

	return LargestModifier * StaticScoreModifier;
}

void URPG01_AIBehavior_StrideAndStrikeTarget::Execute()
{
	ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter();

	Handle = ControlledCharacter->GetAbilitySystemComponent()->OnAbilityEnded.AddUObject(this, &URPG01_AIBehavior_StrideAndStrikeTarget::OnAbilityEnded);

	if (URPG01_GameplayStatics::IsInWeaponRange(this, ControlledCharacter, TargetCharacter, WeaponSlotTag))
	{
		StrikeTarget();
		return;
	}

	FHitResult HitResult;
	HitResult.ImpactPoint = TargetLocation;
	HitResult.bBlockingHit = true;

	FGameplayEventData Payload;
	Payload.TargetData.Add(new FGameplayAbilityTargetData_SingleTargetHit(HitResult));

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(ControlledCharacter, RPG01::EVENT::Ability_Stride, Payload);
}

void URPG01_AIBehavior_StrideAndStrikeTarget::OnExecutionFinished(const bool bWasCancelled)
{
	if (ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter())
	{
		ControlledCharacter->GetAbilitySystemComponent()->OnAbilityEnded.Remove(Handle);
	}
}

void URPG01_AIBehavior_StrideAndStrikeTarget::OnAbilityEnded(const FAbilityEndedData& AbilityData)
{
	if (AbilityData.AbilityThatEnded->IsA(URPG01_CharacterAction_Strike::StaticClass()))
	{
		FinishExecute(true);
	}
	else if (AbilityData.AbilityThatEnded->IsA(URPG01_CharacterAction_Stride::StaticClass()))
	{
		if (AbilityData.bWasCancelled)
		{
			FinishExecute(false);
			return;
		}

		ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter();
		if (!URPG01_GameplayStatics::IsInWeaponRange(this, ControlledCharacter, TargetCharacter, WeaponSlotTag))
		{
			FinishExecute(false);
			return;
		}

		StrikeTarget();
	}
}

void URPG01_AIBehavior_StrideAndStrikeTarget::StrikeTarget()
{
	ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter();

	if (ControlledCharacter->GetRPGAbilitySystemComponent()->GetRemainingActionCount() == 0)
	{
		FinishExecute(false);
		return;
	}

	FHitResult HitResult(TargetCharacter, nullptr, FVector::ZeroVector, FVector::ZeroVector);
	HitResult.bBlockingHit = true;

	FGameplayEventData Payload;
	Payload.TargetData.Add(new FGameplayAbilityTargetData_SingleTargetHit(HitResult));

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(ControlledCharacter, RPG01::EVENT::Ability_Strike_MainHand, Payload);
}

#pragma endregion StrideAndStrikeTarget

#pragma region StrideToTarget

float URPG01_AIBehavior_StrideToTarget::CalculateScore()
{
	ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter();

	const int32 RemainingActions = ControlledCharacter->GetRPGAbilitySystemComponent()->GetRemainingActionCount();
	if (RemainingActions == 0)
	{
		return -1.f;
	}

	bHasToMove = false;
	TargetCharacter = nullptr;

	const float StrideSpeed = ControlledCharacter->GetCharacterSheetComponent()->GetSpeedInMeters();
	const float RemainingSpeed = FMath::Max(0, RemainingActions) * StrideSpeed; // Reserve one action to strike

	float LargestModifier = -1.f;

	// TODO get only perceived characters
	URPG01_EncounterComponent* EncounterComponent = URPG01_GameplayStatics::GetEncounterComponent(BehaviorComponent);
	const TArray<ARPG01_Character_Base*> EncounterCharacters = EncounterComponent->GetEncounterCharacters();
	
	for (ARPG01_Character_Base* Character : EncounterCharacters)
	{
		if (!IsValid(Character) || Character == ControlledCharacter || !Character->IsAlive())
		{
			continue;
		}

		if (FGenericTeamId::GetAttitude(Character, ControlledCharacter) != ETeamAttitude::Hostile)
		{
			continue;
		}

		FVector ClosestFreeLocation = URPG01_GameplayStatics::GetClosestFreeLocationsNextToCharacter(ControlledCharacter, Character);
		if (ClosestFreeLocation.IsNearlyZero())
		{
			continue;
		}

		if (!UNavigationSystemV1::K2_ProjectPointToNavigation(ControlledCharacter, ClosestFreeLocation, ClosestFreeLocation, nullptr, {}))
		{
			continue;
		}

		FAIMoveRequest MoveRequest;
		FNavPathSharedPtr NavPathPtr;
		if (!URPG01_NavigationStatics::FindPathToTargetLocation(AIController, ClosestFreeLocation, MoveRequest, NavPathPtr, RemainingSpeed))
		{
			continue;
		}

		// Closer target => larger modifier
		const float Distance = URPG01_GameplayStatics::GetDistanceBetween(ControlledCharacter, Character);
		const float DistanceModifier = DistanceModifierCurve->GetFloatValue(RemainingSpeed / Distance);

		UE_VLOG_ARROW(AIController, LogTemp, Warning, ControlledCharacter->GetActorLocation(), Character->GetActorLocation(), FColor::Cyan, TEXT("URPG01_AIBehavior_StrideToTarget: Distance='%f' (Modifier='%f')"), Distance, DistanceModifier);
		UE_VLOG_ARROW(AIController, LogTemp, Warning, ControlledCharacter->GetActorLocation(), Character->GetActorLocation(), FColor::Yellow, TEXT("Distance: %f (%f)"), Distance, DistanceModifier);

		if (FMath::IsNearlyZero(DistanceModifier))
		{
			continue;
		}

		bHasToMove = true;

		// less actions to move to target => larger modifier
		const int32 StrideActionCost = FMath::CeilToInt32(Distance / StrideSpeed);
		const float ActionModifier = ActionModifierCurve ? ActionModifierCurve->GetFloatValue(StrideActionCost / float(RemainingActions)) : -1.f;

		const float TotalModifier = DistanceModifier * ActionModifier;

		if (TotalModifier > LargestModifier)
		{
			LargestModifier = TotalModifier;
			TargetCharacter = Character;
			TargetLocation = ClosestFreeLocation;
		}
	}

	return LargestModifier * StaticScoreModifier;
}

void URPG01_AIBehavior_StrideToTarget::Execute()
{
	ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter();

	Handle = ControlledCharacter->GetAbilitySystemComponent()->OnAbilityEnded.AddUObject(this, &URPG01_AIBehavior_StrideToTarget::OnAbilityEnded);

	FHitResult HitResult;
	HitResult.ImpactPoint = TargetLocation;
	HitResult.bBlockingHit = true;

	FGameplayEventData Payload;
	Payload.TargetData.Add(new FGameplayAbilityTargetData_SingleTargetHit(HitResult));

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(ControlledCharacter, RPG01::EVENT::Ability_Stride, Payload);
}

void URPG01_AIBehavior_StrideToTarget::OnExecutionFinished(const bool bWasCancelled)
{
	if (ARPG01_Character_Base* ControlledCharacter = GetControlledCharacter())
	{
		ControlledCharacter->GetAbilitySystemComponent()->OnAbilityEnded.Remove(Handle);
	}
}

void URPG01_AIBehavior_StrideToTarget::OnAbilityEnded(const FAbilityEndedData& AbilityData)
{
	if (AbilityData.AbilityThatEnded->IsA(URPG01_CharacterAction_Stride::StaticClass()))
	{
		FinishExecute(true);
	}
}

#pragma endregion StrideToTarget
