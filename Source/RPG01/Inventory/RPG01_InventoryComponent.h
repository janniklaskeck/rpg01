// Copyright (c) 2026, Jan-Niklas Keck

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPG01_InventoryComponent.generated.h"

class URPG01_InventoryItemInstance;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RPG01_API URPG01_InventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URPG01_InventoryComponent();

protected:

	virtual void BeginPlay() override;

public:

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:

	UFUNCTION(BlueprintCallable)
	URPG01_InventoryItemInstance* AddItemToInventory(URPG01_InventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable)
	URPG01_InventoryItemInstance* RemoveItemFromInventory(URPG01_InventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable)
	URPG01_InventoryItemInstance* TransferItemToInventory(URPG01_InventoryComponent* TargetInventoryComponent, URPG01_InventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable)
	TArray<URPG01_InventoryItemInstance*> GetItemInstances(URPG01_InventoryItemDataAsset* ItemData);

	UFUNCTION(BlueprintCallable)
	URPG01_InventoryItemInstance* CreateAndAddItemInstance(URPG01_InventoryItemDataAsset* ItemData);

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG01")
	TArray<URPG01_InventoryItemInstance*> Items;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RPG01")
	TArray<URPG01_InventoryItemDataAsset*> InitialItems;

};
