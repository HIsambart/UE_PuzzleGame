// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryComponent.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UInventoryComponent> InventoryComponent;
	
	void NativeConstruct() override;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void OnInventoryChanged();

private:
	FTimerHandle InventoryBindTimerHandle;
};
