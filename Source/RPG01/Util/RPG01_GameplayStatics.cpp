// Copyright (c) 2026, Jan-Niklas Keck


#include "Util/RPG01_GameplayStatics.h"

#include "Character/RPG01_Character_Base.h"
#include "Character/RPG01_CharacterSheetComponent.h"
#include "Core/RPG01_EncounterComponent.h"
#include "Core/RPG01_GameMode_Game.h"
#include "Core/Subsystem/RPG01_DiceRollSubsystem.h"
#include "Core/Subsystem/RPG01_SelectionSubsystem.h"
#include "Inventory/RPG01_InventoryComponent_Character.h"
#include "Inventory/RPG01_InventoryItem.h"
#include "Player/RPG01_PlayerController.h"
#include "Player/RPG01_PlayerPawn.h"
#include "UI/RPG01_HUD_Game.h"
#include "Core/RPG01_GameInstance.h"
#include "Core/RPG01_CharacterManagerComponent.h"
#include "Player/RPG01_PlayerCameraManager.h"

#include "Abilities/GameplayAbilityTargetTypes.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

ARPG01_PlayerController* URPG01_GameplayStatics::GetPlayerController(const UObject* WorldContextObject)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(WorldContextObject, 0);

	return Cast<ARPG01_PlayerController>(PlayerController);
}

ARPG01_PlayerCameraManager* URPG01_GameplayStatics::GetPlayerCameraManager(const UObject* WorldContextObject)
{
	ARPG01_PlayerController* PlayerController = GetPlayerController(WorldContextObject);
	if (!PlayerController)
	{
		return nullptr;
	}

	ARPG01_PlayerCameraManager* PCM = Cast<ARPG01_PlayerCameraManager>(PlayerController->PlayerCameraManager);
	return PCM;
}

ARPG01_PlayerPawn* URPG01_GameplayStatics::GetPlayerPawn(const UObject* WorldContextObject)
{
	ARPG01_PlayerController* PlayerController = GetPlayerController(WorldContextObject);

	return PlayerController->GetPawn<ARPG01_PlayerPawn>();
}

ARPG01_GameMode_Game* URPG01_GameplayStatics::GetGameMode(const UObject* WorldContextObject)
{
	AGameModeBase* GameMode = UGameplayStatics::GetGameMode(WorldContextObject);

	return Cast<ARPG01_GameMode_Game>(GameMode);
}

URPG01_CharacterManagerComponent* URPG01_GameplayStatics::GetCharacterManagerComponent(const UObject* WorldContextObject)
{
	ARPG01_GameMode_Game* GameMode = GetGameMode(WorldContextObject);
	if (!GameMode)
	{
		return nullptr;
	}

	return GameMode->GetCharacterManagerComponent();
}

URPG01_EncounterComponent* URPG01_GameplayStatics::GetEncounterComponent(const UObject* WorldContextObject)
{
	ARPG01_GameMode_Game* GameMode = GetGameMode(WorldContextObject);
	return GameMode->GetEncounterComponent();
}

URPG01_SelectionSubsystem* URPG01_GameplayStatics::GetSelectionSubsystem(const UObject* WorldContextObject)
{
	ARPG01_PlayerController* PlayerController = GetPlayerController(WorldContextObject);
	if (!PlayerController)
	{
		return nullptr;
	}

	return PlayerController->GetLocalPlayer()->GetSubsystem<URPG01_SelectionSubsystem>();
}

URPG01_DiceRollSubsystem* URPG01_GameplayStatics::GetDiceRollSubsystem(const UObject* WorldContextObject)
{
	ARPG01_PlayerController* PlayerController = GetPlayerController(WorldContextObject);
	if (!PlayerController)
	{
		return nullptr;
	}

	return PlayerController->GetLocalPlayer()->GetSubsystem<URPG01_DiceRollSubsystem>();
}

ARPG01_HUD_Game* URPG01_GameplayStatics::GetHUD(const UObject* WorldContextObject)
{
	return GetPlayerController(WorldContextObject)->GetHUD<ARPG01_HUD_Game>();
}

bool URPG01_GameplayStatics::IsInWeaponRange(
	const UObject* WorldContextObject,
	ARPG01_Character_Base* SourceCharacter, 
	ARPG01_Character_Base* TargetCharacter, 
	const FGameplayTag WeaponSlot)
{
	if (!WorldContextObject || !SourceCharacter || !TargetCharacter)
	{
		return false;
	}

	if (!HasLineOfSightToActor(SourceCharacter, TargetCharacter))
	{
		return false;
	}

	const float DistanceBetweenCharacters = GetDistanceBetween(SourceCharacter, TargetCharacter);
	
	URPG01_InventoryItemInstance* EquippedWeapon = SourceCharacter->GetCharacterInventoryComponent()->GetEquippedItem(WeaponSlot);

	const float WeaponRange = EquippedWeapon ? EquippedWeapon->GetWeaponItemData()->Range : 0.f;
	const float CharacterRange = SourceCharacter->GetCharacterSheetComponent()->GetMeleeRangeInMeters(); // Large characters have innate further range

	const bool bIsWithinWeaponRange = FMath::Max(WeaponRange, CharacterRange) >= DistanceBetweenCharacters;

	return bIsWithinWeaponRange;
}

bool URPG01_GameplayStatics::IsInInteractRange(
	const UObject* WorldContextObject, 
	ARPG01_Character_Base* SourceCharacter, 
	AActor* TargetActor)
{
	if (!WorldContextObject || !SourceCharacter || !TargetActor)
	{
		return false;
	}

	if (!HasLineOfSightToActor(SourceCharacter, TargetActor))
	{
		return false;
	}

	const float DistanceBetween = GetDistanceBetween(SourceCharacter, TargetActor);
	const float CharacterRange = SourceCharacter->GetCharacterSheetComponent()->GetMeleeRangeInMeters(); // Large characters have innate further range

	const bool bIsWithinWeaponRange = CharacterRange >= DistanceBetween;

	return true;
}

bool URPG01_GameplayStatics::HasLineOfSightToLocation(ARPG01_Character_Base* SourceCharacter, const FVector& TargetLocation, const bool bTraceAtSourceCharacterHeight)
{
	// TODO
	return true;
}

bool URPG01_GameplayStatics::HasLineOfSightToActor(ARPG01_Character_Base* SourceCharacter, AActor* TargetActor)
{
	// TODO
	return true;
}

float URPG01_GameplayStatics::GetDistanceBetween(AActor* SourceActor, AActor* TargetActor)
{
	if (!ensure(SourceActor) || !ensure(TargetActor))
	{
		return -1.f;
	}

	FVector DirectionToTarget;
	float DistanceToTarget;

	const FVector VectorToTarget = SourceActor->GetActorLocation() - TargetActor->GetActorLocation();
	VectorToTarget.ToDirectionAndLength(DirectionToTarget, DistanceToTarget);

	const float SourceCharacterRadius = SourceActor->GetSimpleCollisionRadius();
	const float TargetCharacterRadius = TargetActor->GetSimpleCollisionRadius();

	const float DistanceBetweenCharacters = DistanceToTarget - SourceCharacterRadius - TargetCharacterRadius;
	return DistanceBetweenCharacters;
}

TArray<FVector> URPG01_GameplayStatics::GetDiamondFormationLocations(const UObject* WorldContextObject, ARPG01_Character_Base* DiamondTipCharacter, const FVector DiamondTipLocation, const float AgentRadius)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);
	if (!World)
	{
		return {};
	}

	return {};
}

TArray<FVector> URPG01_GameplayStatics::GetFreeLocationsNextToLocation(const UObject* WorldContextObject, const FVector TargetLocation, const float RadiusToTargetLocation, const float TargetLocationRadius)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);
	if (!World)
	{
		return {};
	}

	const float CombinedRadius = TargetLocationRadius + RadiusToTargetLocation;

	const float AngleRad = FMath::Asin(TargetLocationRadius / CombinedRadius);
	const int32 PossibleLocationCount = FMath::Floor(PI / AngleRad);
	const float AngleOffset = 360.f / PossibleLocationCount;

	TArray<FVector> FreeLocations;
	FHitResult HitResult;
	const FCollisionShape Shape = FCollisionShape::MakeSphere(TargetLocationRadius);
	const FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(URPG01_GameplayStatics_GetFreeLocationsNextToLocation));

	for (int32 Index = 0; Index < PossibleLocationCount; Index++)
	{
		const float AngleDeg = Index * AngleOffset;
		const FVector Direction = FRotator(0.f, AngleDeg, 0.f).RotateVector(FVector::ForwardVector);
		const FVector Offset = Direction * CombinedRadius;
		const FVector PotentialFreeLocation = TargetLocation + Offset;

		if (!World->SweepSingleByChannel(HitResult, PotentialFreeLocation, PotentialFreeLocation, FQuat::Identity, ECC_WorldStatic, Shape, QueryParams))
		{
			FreeLocations.Add(PotentialFreeLocation);
		}
		UE_VLOG_SPHERE(WorldContextObject, LogTemp, Warning, PotentialFreeLocation, Shape.GetCapsuleRadius(), HitResult.bBlockingHit ? FColor::Red : FColor::Green, TEXT("Potential Free Location"));
	}

	return FreeLocations;
}

TArray<FVector> URPG01_GameplayStatics::GetFreeLocationsNextToCharacter(ARPG01_Character_Base* SourceCharacter, ARPG01_Character_Base* TargetCharacter, const float ExtraGap)
{
	if (!SourceCharacter || !TargetCharacter)
	{
		return {};
	}

	const float SourceRadius = SourceCharacter->GetNavAgentPropertiesRef().AgentRadius;
	const float TargetRadius = TargetCharacter->GetNavAgentPropertiesRef().AgentRadius;

	const float CombinedRadius = SourceRadius + TargetRadius + FMath::Max(0.f, ExtraGap); // Total Distance from TargetCharacter location
	const TArray<FVector> FreeLocations = GetFreeLocationsNextToLocation(SourceCharacter, TargetCharacter->GetActorLocation(), CombinedRadius, SourceRadius);

	return FreeLocations;
}

FVector URPG01_GameplayStatics::GetClosestFreeLocationsNextToCharacter(ARPG01_Character_Base* SourceCharacter, ARPG01_Character_Base* TargetCharacter, const float ExtraGap /*= 20.f*/)
{
	const TArray<FVector>& FreeLocations = GetFreeLocationsNextToCharacter(SourceCharacter, TargetCharacter, ExtraGap);
	if (FreeLocations.IsEmpty())
	{
		return FVector::ZeroVector;
	}

	// SourceCharacter is checked in GetFreeLocationsNextToCharacter already
	const FVector SourceLocation = SourceCharacter->GetActorLocation();

	float ClosestDistance = MAX_flt;
	FVector ClosestFreeLocation = FVector::ZeroVector;
	for (const FVector& Location : FreeLocations)
	{
		const float Distance = FVector::DistSquared(SourceLocation, Location);

		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestFreeLocation = Location;
		}
	}

	return ClosestFreeLocation;
}

TArray<ARPG01_Character_Base*> URPG01_GameplayStatics::GetNearbyAlliesOfCharacter(ARPG01_Character_Base* Character, const float MaxRange)
{
	if (!Character)
	{
		return {};
	}

	const ERPG01_Faction CharacterFaction = static_cast<ERPG01_Faction>(Character->GetGenericTeamId().GetId());

	URPG01_CharacterManagerComponent* CharacterManagerComponet = URPG01_GameplayStatics::GetCharacterManagerComponent(Character);
	const TArray<ARPG01_Character_Base*>& CharactersOfFaction = CharacterManagerComponet->GetAllCharactersOfFaction(CharacterFaction);

	// Special case for player characters, just return all player party characters, not matter the distance
	if (CharacterFaction == ERPG01_Faction::PlayerGroup || MaxRange < 0.f)
	{
		return CharactersOfFaction;
	}

	const FVector CharacterLocation = Character->GetActorLocation();

	UE_VLOG_WIRESPHERE(Character, LogTemp, Warning, CharacterLocation, MaxRange, FColor::Yellow, TEXT("Checking for nearby allies..."));

	TArray<ARPG01_Character_Base*> CharactersInRange;
	for (ARPG01_Character_Base* AlliedCharacter : CharactersOfFaction)
	{
		const float DistanceSquared = FVector::DistSquared(CharacterLocation, AlliedCharacter->GetActorLocation());
		if (DistanceSquared < FMath::Square(MaxRange))
		{
			CharactersInRange.Add(AlliedCharacter);
		}
	}

	return CharactersInRange;
}

FGameplayAbilityTargetDataHandle URPG01_GameplayStatics::MakeTargetDataHandleFromHitResult(const FHitResult& HitResult)
{
	return FGameplayAbilityTargetDataHandle(new FGameplayAbilityTargetData_SingleTargetHit(HitResult));
}

void URPG01_GameplayStatics::FocusCameraOnCharacter(ARPG01_Character_Base* Character)
{
	if (!Character)
	{
		return;
	}

	ARPG01_PlayerCameraManager* PCM = GetPlayerCameraManager(Character);
	if (PCM)
	{
		PCM->CameraFocusOnCharacter(Character);
	}
}

void URPG01_GameplayStatics::FollowCameraOnCharacter(const UObject* WorldContextObject, ARPG01_Character_Base* CharacterToFollow)
{
	if (!WorldContextObject)
	{
		return;
	}

	ARPG01_PlayerCameraManager* PCM = GetPlayerCameraManager(WorldContextObject);
	if (PCM)
	{
		PCM->CameraFollowCharacter(CharacterToFollow);
	}
}

bool URPG01_GameplayStatics::SelectPlayerCharacter(const UObject* WorldContextObject, ARPG01_Character_Base* Character)
{
	URPG01_SelectionSubsystem* SelectionSubsystem = GetSelectionSubsystem(WorldContextObject);
	if (!SelectionSubsystem)
	{
		return false;
	}
	return SelectionSubsystem->SelectPlayerCharacter(Character);
}

ARPG01_Character_Base* URPG01_GameplayStatics::GetSelectedPlayerCharacter(const UObject* WorldContextObject)
{
	URPG01_SelectionSubsystem* SelectionSubsystem = GetSelectionSubsystem(WorldContextObject);
	if (!SelectionSubsystem)
	{
		return nullptr;
	}
	return SelectionSubsystem->GetSelectedPlayerCharacter();
}
