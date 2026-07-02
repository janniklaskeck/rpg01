// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Inventory/RPG01_InventoryComponent.h"
#include "GameplayTagContainer.h"
#include "RPG01_InventoryComponent_Character.generated.h"

class UAbilitySystemComponent;
class URPG01_InventoryItemInstance;
class ARPG01_Character_Base;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_InventoryComponent_Character : public URPG01_InventoryComponent
{
	GENERATED_BODY()

public:

	URPG01_InventoryComponent_Character();

protected:

	virtual void BeginPlay() override;

public:

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:

	UFUNCTION(BlueprintCallable)
	bool CanEquip(URPG01_InventoryItemInstance* Item, const FGameplayTag SlotTag) const;

	UFUNCTION(BlueprintCallable)
	URPG01_InventoryItemInstance* EquipItem(URPG01_InventoryItemInstance* Item, const FGameplayTag SlotTag);

	UFUNCTION(BlueprintCallable)
	URPG01_InventoryItemInstance* UnequipItem(const FGameplayTag SlotTag);

public:

	UFUNCTION(BlueprintPure)
	URPG01_InventoryItemInstance* GetEquippedItem(UPARAM(meta=(Categories="RPG01.Item.Slot")) const FGameplayTag SlotTag);

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEquipmentChangedEvent, const FGameplayTag, ItemSlotTag, URPG01_InventoryItemInstance*, ItemInstance);

	UPROPERTY(BlueprintAssignable)
	FEquipmentChangedEvent OnItemEquipped;

	UPROPERTY(BlueprintAssignable)
	FEquipmentChangedEvent OnItemUnequipped;

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG01")
	TMap<FGameplayTag, URPG01_InventoryItemInstance*> EquippedItems;

private:

	UPROPERTY(Transient)
	TObjectPtr<ARPG01_Character_Base> OwnerCharacter;

	UPROPERTY(Transient)
	TObjectPtr<UAbilitySystemComponent> ASC;

};
