// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RPG01_GameplayStatics.generated.h"

class ARPG01_PlayerController;
class ARPG01_PlayerPawn;
class ARPG01_GameMode_Game;
class URPG01_PlayerPartyComponent;
class URPG01_EncounterComponent;
class ARPG01_HUD_Game;
class URPG01_DiceRollSubsystem;
class URPG01_CharacterManagerComponent;
class ARPG01_PlayerCameraManager;


UCLASS()
class RPG01_API URPG01_GameplayStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true", DisplayName = "GetRPGPlayerController"))
	static ARPG01_PlayerController* GetPlayerController(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true", DisplayName = "GetRPGPlayerCameraManager"))
	static ARPG01_PlayerCameraManager* GetPlayerCameraManager(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true", DisplayName = "GetRPGPlayerPawn"))
	static ARPG01_PlayerPawn* GetPlayerPawn(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true", DisplayName = "GetRPGGameMode"))
	static ARPG01_GameMode_Game* GetGameMode(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static URPG01_CharacterManagerComponent* GetCharacterManagerComponent(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static URPG01_EncounterComponent* GetEncounterComponent(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static URPG01_SelectionSubsystem* GetSelectionSubsystem(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static URPG01_DiceRollSubsystem* GetDiceRollSubsystem(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"), DisplayName = "GetRPGHUD")
	static ARPG01_HUD_Game* GetHUD(const UObject* WorldContextObject);

public:

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static bool IsInWeaponRange(
		const UObject* WorldContextObject,
		ARPG01_Character_Base* SourceCharacter,
		ARPG01_Character_Base* TargetCharacter,
		const FGameplayTag WeaponSlot);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static bool IsInInteractRange(
		const UObject* WorldContextObject,
		ARPG01_Character_Base* SourceCharacter,
		AActor* TargetActor);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "SourceCharacter", UnsafeDuringActorConstruction = "true"))
	static bool HasLineOfSightToActor(ARPG01_Character_Base* SourceCharacter, AActor* TargetActor);
	
	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "SourceCharacter", UnsafeDuringActorConstruction = "true"))
	static bool HasLineOfSightToLocation(ARPG01_Character_Base* SourceCharacter, const FVector& TargetLocation, const bool bTraceAtSourceCharacterHeight);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "SourceActor", UnsafeDuringActorConstruction = "true"))
	static float GetDistanceBetween(AActor* SourceActor, AActor* TargetActor);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static TArray<FVector> GetDiamondFormationLocations(const UObject* WorldContextObject, ARPG01_Character_Base* DiamondTipCharacter, const FVector DiamondTipLocation, const float AgentRadius);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static TArray<FVector> GetFreeLocationsNextToLocation(const UObject* WorldContextObject, const FVector TargetLocation, const float RadiusToTargetLocation, const float TargetLocationRadius);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "SourceCharacter", UnsafeDuringActorConstruction = "true"))
	static TArray<FVector> GetFreeLocationsNextToCharacter(ARPG01_Character_Base* SourceCharacter, ARPG01_Character_Base* TargetCharacter, const float ExtraGap = 20.f);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "SourceCharacter", UnsafeDuringActorConstruction = "true"))
	static FVector GetClosestFreeLocationsNextToCharacter(ARPG01_Character_Base* SourceCharacter, ARPG01_Character_Base* TargetCharacter, const float ExtraGap = 20.f);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "Character", UnsafeDuringActorConstruction = "true"))
	static TArray<ARPG01_Character_Base*> GetNearbyAlliesOfCharacter(ARPG01_Character_Base* Character, const float MaxRange = -1.f);

public:

	UFUNCTION(BlueprintCallable, Category = "RPG01")
	static FGameplayAbilityTargetDataHandle MakeTargetDataHandleFromHitResult(const FHitResult& HitResult);

public:

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "Character", UnsafeDuringActorConstruction = "true"))
	static void FocusCameraOnCharacter(ARPG01_Character_Base* Character);

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static void FollowCameraOnCharacter(const UObject* WorldContextObject, ARPG01_Character_Base* CharacterToFollow);

public:

	UFUNCTION(BlueprintCallable, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static bool SelectPlayerCharacter(const UObject* WorldContextObject, ARPG01_Character_Base* Character);

	UFUNCTION(BlueprintPure, Category = "RPG01", meta = (WorldContext = "WorldContextObject", UnsafeDuringActorConstruction = "true"))
	static ARPG01_Character_Base* GetSelectedPlayerCharacter(const UObject* WorldContextObject);
};
