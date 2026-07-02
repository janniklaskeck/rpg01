// Copyright (c) 2026, Jan-Niklas Keck


#include "RPG01_InventoryComponent.h"
#include "RPG01_InventoryItem.h"

URPG01_InventoryComponent::URPG01_InventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void URPG01_InventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	for (URPG01_InventoryItemDataAsset* ItemData : InitialItems)
	{
		CreateAndAddItemInstance(ItemData);
	}

}

void URPG01_InventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

URPG01_InventoryItemInstance* URPG01_InventoryComponent::AddItemToInventory(URPG01_InventoryItemInstance* ItemInstance)
{
	if (!ItemInstance)
	{
		return nullptr;
	}

	if (Items.Contains(ItemInstance))
	{
		return nullptr;
	}

	Items.Add(ItemInstance);

	return ItemInstance;
}

URPG01_InventoryItemInstance* URPG01_InventoryComponent::RemoveItemFromInventory(URPG01_InventoryItemInstance* ItemInstance)
{
	if (!ItemInstance)
	{
		return nullptr;
	}

	const int32 ItemInstanceIndex = Items.Find(ItemInstance);
	if (ItemInstanceIndex == INDEX_NONE)
	{
		return nullptr;
	}

	Items.RemoveAtSwap(ItemInstanceIndex);

	return ItemInstance;
}

URPG01_InventoryItemInstance* URPG01_InventoryComponent::TransferItemToInventory(URPG01_InventoryComponent* TargetInventoryComponent, URPG01_InventoryItemInstance* ItemInstance)
{
	if (!TargetInventoryComponent || !ItemInstance)
	{
		return nullptr;
	}

	const int32 ItemInstanceIndex = Items.Find(ItemInstance);
	if (ItemInstanceIndex == INDEX_NONE)
	{
		return nullptr;
	}

	Items.RemoveAtSwap(ItemInstanceIndex);
	TargetInventoryComponent->AddItemToInventory(ItemInstance);

	return ItemInstance;
}

TArray<URPG01_InventoryItemInstance*> URPG01_InventoryComponent::GetItemInstances(URPG01_InventoryItemDataAsset* ItemData)
{
	if (!ItemData)
	{
		return {};
	}
	TArray<URPG01_InventoryItemInstance*> FilteredItemInstances = Items.FilterByPredicate([ItemData](URPG01_InventoryItemInstance* ItemInstance)
		{
			return ItemInstance && ItemInstance->ItemArchetype == ItemData;
		});

	return FilteredItemInstances;
}

URPG01_InventoryItemInstance* URPG01_InventoryComponent::CreateAndAddItemInstance(URPG01_InventoryItemDataAsset* ItemData)
{
	URPG01_InventoryItemInstance* NewItemInstance = NewObject<URPG01_InventoryItemInstance>(this);
	if (!NewItemInstance)
	{
		return nullptr;
	}

	NewItemInstance->ItemArchetype = ItemData;

	AddItemToInventory(NewItemInstance);

	return NewItemInstance;
}
