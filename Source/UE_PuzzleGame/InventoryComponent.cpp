// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"
#include "GameFramework/PlayerState.h"


// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	
}

void UInventoryComponent::AddKey(UItemData* ItemData, int Amount)
{	
	Inventory.FindOrAdd(ItemData) += Amount;
	OnInventoryChanged.Broadcast();
}

void UInventoryComponent::RemoveKey(UItemData* ItemData, int Amount)
{
	int CurrentAmount = Inventory[ItemData];
	if (CurrentAmount)
	{
		CurrentAmount -= Amount;

		if (CurrentAmount <= 0)
		{
			Inventory.Remove(ItemData);
		}
		else
		{
			Inventory[ItemData] = CurrentAmount;
		}
	}
	OnInventoryChanged.Broadcast();
}

bool UInventoryComponent::HasKey(UItemData* ItemData) const
{
	return Inventory.Contains(ItemData);
}

UInventoryComponent* UInventoryComponent::FindInventory(const AActor* Actor)
{
	if (!Actor)	return nullptr;
	
	// 1. Sur l'acteur lui-même (un coffre, un garde, ou Megan)
	if (UInventoryComponent* Inventory = Actor->FindComponentByClass<UInventoryComponent>())
	{
		return Inventory;
	}
	
	// 2. Sur le PlayerState d'un pawn (pour survivre à la réapparition)
	if (const APawn* Pawn = Cast<APawn>(Actor))
	{
		if (const APlayerState* PlayerState = Pawn->GetPlayerState())
		{
			return PlayerState->FindComponentByClass<UInventoryComponent>();
		}
	}
	
	return nullptr;
}
