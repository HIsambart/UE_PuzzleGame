// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemData.h"
#include "KeyData.generated.h"


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API UKeyData : public UItemData
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KeyData|Settings")
	TObjectPtr<UStaticMesh> Mesh;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KeyData|Settings")
	TObjectPtr<UMaterialInstance> Material;
};
