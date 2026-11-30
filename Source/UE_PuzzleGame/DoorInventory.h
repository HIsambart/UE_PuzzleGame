// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Door.h"
#include "Interactable.h"
#include "ItemData.h"
#include "DoorInventory.generated.h"

class UItemData;
class UInventoryComponent;
/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API ADoorInventory : public ADoor, public IInteractable
{
	GENERATED_BODY()
	
public:
	ADoorInventory();
	
	//IInteractable
	virtual void Interact_Implementation(AActor* InteractingActor) override;
	
protected:
	UPROPERTY(EditAnywhere, Category = "Door|Settings")
	TArray<UItemData*> PrerequisitesItems;
	UPROPERTY(EditAnywhere, Category = "Door|Settings")
	TObjectPtr<UItemData> TestItem;
	
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<UInventoryComponent> InventoryComponent;
};
