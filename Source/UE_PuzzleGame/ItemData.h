// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemData.generated.h"


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API UItemData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ItemData|Settings")
	FText Name;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ItemData|Settings")
	TObjectPtr<UTexture2D> Sprite;
};
