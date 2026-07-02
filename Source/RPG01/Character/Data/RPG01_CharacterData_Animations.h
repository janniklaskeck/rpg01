// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RPG01_CharacterData_Animations.generated.h"


UCLASS(BlueprintType)
class RPG01_API URPG01_CharacterData_Animations : public UDataAsset
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable)
	UAnimMontage* GetRandomMainHandStrikeMontage() const
	{
		if (MainHandStrikeMontages.IsEmpty())
		{
			return nullptr;
		}

		const int32 RandomIndex = FMath::RandRange(0, MainHandStrikeMontages.Num() - 1);
		return MainHandStrikeMontages[RandomIndex];
	}

	UFUNCTION(BlueprintCallable)
	UAnimMontage* GetRandomSpellAttackMontage() const
	{
		if (SpellAttackMontages.IsEmpty())
		{
			return nullptr;
		}

		const int32 RandomIndex = FMath::RandRange(0, SpellAttackMontages.Num() - 1);
		return SpellAttackMontages[RandomIndex];
	}

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<UAnimMontage*> DeathMontages;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<UAnimMontage*> HitReactionMontages;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<UAnimMontage*> MainHandStrikeMontages;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RPG01")
	TArray<UAnimMontage*> SpellAttackMontages;

};
