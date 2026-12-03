// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryWidget.h"

#include "InventoryComponent.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, "Try Find Inventory");
	
	APlayerController* PlayerController = GetOwningPlayer();
	AActor* Actor = PlayerController->GetPawn();
	if (!PlayerController) { return; }
	
	InventoryComponent = UInventoryComponent::FindInventory(Actor);
	if (!IsValid(InventoryComponent))
	{
		GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Red, "Event not added");
		return;
	}
	if (!InventoryComponent->OnInventoryChanged.IsAlreadyBound(this, &UInventoryWidget::OnInventoryChanged))
	{
		InventoryComponent->OnInventoryChanged.AddDynamic(this, &UInventoryWidget::OnInventoryChanged);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, "Event Added");
	}
};

// void UInventoryWidget::OnInventoryChanged()
// {
// 	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, "Inventory Changed");
// }