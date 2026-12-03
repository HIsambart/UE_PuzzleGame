// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryWidget.h"

#include "InventoryComponent.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Yellow, "Spawn Widget");
	
	APlayerController* PlayerController = GetOwningPlayer();
	if (!PlayerController) { return; }
	
	UInventoryComponent* InventoryComponent = UInventoryComponent::FindInventory(PlayerController);
	if (!IsValid(InventoryComponent))
	{
		GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Red, "Event not added");
		return;
	}
	if (!InventoryComponent->OnInventoryChanged.IsAlreadyBound(this, &UInventoryWidget::OnInventoryChanged))
	{
		InventoryComponent->OnInventoryChanged.AddDynamic(this, &UInventoryWidget::OnInventoryChanged);
		GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Yellow, "Event Added");
	}
};

void UInventoryWidget::OnInventoryChanged()
{
	
	GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Yellow, "Inventory Changed");
	
}