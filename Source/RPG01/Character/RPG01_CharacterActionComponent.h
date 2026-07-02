// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_CharacterActionComponent.generated.h"

class UAbilitySystemComponent;
class ARPG01_Character_Base;
class URPG01_CharacterActionDataAsset;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_CharacterActionComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URPG01_CharacterActionComponent();

protected:

	virtual void BeginPlay() override;

public:

	UFUNCTION(BlueprintCallable)
	void SetAbilityData(URPG01_CharacterActionDataAsset* ActionData, const int32 Index);

	UFUNCTION(BlueprintCallable)
	URPG01_CharacterActionDataAsset* GetActionData(const int32 Index) const;

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FActionDataChanged, int32, Index, URPG01_CharacterActionDataAsset*, ActionData);

	UPROPERTY(BlueprintAssignable)
	FActionDataChanged OnActionDataChanged;

private:

	UPROPERTY(VisibleAnywhere)
	TMap<int32, URPG01_CharacterActionDataAsset*> ActionDataMap;

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> OwnerCharacter;

	UPROPERTY(Transient)
	TObjectPtr<UAbilitySystemComponent> ASC;

};
