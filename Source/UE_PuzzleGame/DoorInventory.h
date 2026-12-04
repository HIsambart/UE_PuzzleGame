// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Door.h"
#include "Interactable.h"
#include "ItemData.h"
#include "DoorInventory.generated.h"

class UWidgetComponent;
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
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//IInteractable
	virtual void Interact_Implementation(AActor* InteractingActor) override;
	virtual void SetPromptVisible_Implementation(AActor* InteractingActor, bool IsActive) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Door|Settings")
	TArray<UItemData*> PrerequisitesItems;
	
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<UInventoryComponent> InventoryComponent;
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<UWidgetComponent> WidgetComp;
};
