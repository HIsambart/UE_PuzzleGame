// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryWidget.h"

#include "InventoryComponent.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	APlayerController* PlayerController = GetOwningPlayer();
	AActor* Actor = PlayerController->GetPawn();
	if (!PlayerController) { return; }
	
	InventoryComponent = UInventoryComponent::FindInventory(Actor);
	if (!IsValid(InventoryComponent))
	{
		return;
	}
	if (!InventoryComponent->OnInventoryChanged.IsAlreadyBound(this, &UInventoryWidget::OnInventoryChanged))
	{
		InventoryComponent->OnInventoryChanged.AddDynamic(this, &UInventoryWidget::OnInventoryChanged);
	}
}