// Copyright (c) 2026, Jan-Niklas Keck


#include "Inventory/RPG01_InventoryComponent_Character.h"

#include "Tags/RPG01_GameplayTags.h"
#include "Character/RPG01_Character_Base.h"

#include "AbilitySystemComponent.h"
#include "RPG01_InventoryItem.h"

URPG01_InventoryComponent_Character::URPG01_InventoryComponent_Character()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	EquippedItems.Add({ RPG01::ITEM::SLOT::MainHand , nullptr });
	EquippedItems.Add({ RPG01::ITEM::SLOT::OffHand , nullptr });
	EquippedItems.Add({ RPG01::ITEM::SLOT::Armor , nullptr });
}

void URPG01_InventoryComponent_Character::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = GetOwner<ARPG01_Character_Base>();
	ASC = OwnerCharacter->GetAbilitySystemComponent();

}

void URPG01_InventoryComponent_Character::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

bool URPG01_InventoryComponent_Character::CanEquip(URPG01_InventoryItemInstance* Item, const FGameplayTag Slot) const
{
	if (!ensure(Item) || !ensure(Item->ItemArchetype))
	{
		return false;
	}

	if (!EquippedItems.Contains(Slot))
	{
		return false;
	}

	return true;
}

URPG01_InventoryItemInstance* URPG01_InventoryComponent_Character::EquipItem(URPG01_InventoryItemInstance* Item, const FGameplayTag Slot)
{
	if (!CanEquip(Item, Slot))
	{
		return nullptr;
	}

	if (!RemoveItemFromInventory(Item))
	{
		return nullptr;
	}

	if (Item->ItemArchetype->Type == ERPG01_Item_Type::Weapon_2H)
	{
		// Unequip both hand slots for 2handed weapons

		URPG01_InventoryItemInstance* MainHandEquippedItem = GetEquippedItem(RPG01::ITEM::SLOT::MainHand);
		if (MainHandEquippedItem && !UnequipItem(RPG01::ITEM::SLOT::MainHand))
		{
			return nullptr;
		}

		URPG01_InventoryItemInstance* OffHandEquippedItem = GetEquippedItem(RPG01::ITEM::SLOT::OffHand);
		if (OffHandEquippedItem && !UnequipItem(RPG01::ITEM::SLOT::OffHand))
		{
			return nullptr;
		}
	}
	else
	{
		URPG01_InventoryItemInstance* EquippedItem = GetEquippedItem(Slot);
		if (EquippedItem && !UnequipItem(Slot))
		{
			return nullptr;
		}
	}

	

	EquippedItems[Slot] = Item;
	OnItemEquipped.Broadcast(Slot, Item);

	return Item;
}

URPG01_InventoryItemInstance* URPG01_InventoryComponent_Character::UnequipItem(const FGameplayTag Slot)
{
	URPG01_InventoryItemInstance* Item = EquippedItems[Slot];
	if (Item && !AddItemToInventory(EquippedItems[Slot]))
	{
		return nullptr;
	}
	
	EquippedItems[Slot] = nullptr;
	OnItemUnequipped.Broadcast(Slot, Item);

	return Item;
}

URPG01_InventoryItemInstance* URPG01_InventoryComponent_Character::GetEquippedItem(const FGameplayTag Slot)
{
	URPG01_InventoryItemInstance** ItemPtr = EquippedItems.Find(Slot);
	if (!ItemPtr || *ItemPtr == nullptr)
	{
		return nullptr;
	}

	return *ItemPtr;
}
