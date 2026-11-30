// Fill out your copyright notice in the Description page of Project Settings.


#include "DoorInventory.h"
#include "InventoryComponent.h"


ADoorInventory::ADoorInventory()
{
	PrimaryActorTick.bCanEverTick = true;
	
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
}

void ADoorInventory::Interact_Implementation(AActor* InteractingActor)
{
	if (bIsOpen) return;
	
	UInventoryComponent* ActorInventory = UInventoryComponent::FindInventory(InteractingActor);
	if (!ActorInventory) return;
	
	for (UItemData* ItemData : PrerequisitesItems)
	{
		if (!ActorInventory->Inventory.Contains(ItemData)) return;
	}
	
	for (UItemData* ItemData : PrerequisitesItems)
	{
		if (ActorInventory->Inventory.Contains(ItemData))
		{
			ActorInventory->Inventory.Remove(ItemData);
		}
	}
	
	bIsOpen = true;
}
