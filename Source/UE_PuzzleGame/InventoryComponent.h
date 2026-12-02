// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"


class UItemData;

// Déclare le type du delegate (sans paramètres ici)
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UE_PUZZLEGAME_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryComponent();
	
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Inventory|Settings")
	TMap<UItemData*, int> Inventory;
	UPROPERTY(BlueprintAssignable, Category = "Inventory|Settings")
	FOnInventoryChanged OnInventoryChanged;
	
	void AddKey(UItemData* ItemData, int Amount);
	void RemoveKey(UItemData* ItemData, int Amount);
	bool HasKey(UItemData* ItemData) const;
	
	const TMap<UItemData*, int>& GetInventory() const { return Inventory; }
	
	// Trouve l'inventaire d'un acteur, où qu'il soit rangé (voir 2.2)
	static UInventoryComponent* FindInventory(const AActor* Actor);
	
};
