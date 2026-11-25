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
	for (UItemData* ItemData : PrerequisitesItems)
	{
		if (!InventoryComponent->Inventory.Contains(ItemData)) return;
	}
	
	bIsOpen = true;
}
