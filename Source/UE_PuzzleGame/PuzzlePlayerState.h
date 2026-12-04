// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PuzzlePlayerState.generated.h"

class UInventoryComponent;


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API APuzzlePlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	APuzzlePlayerState();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState|Spawn")
	FTransform SpawnTransform;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState|InventoryComponent", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInventoryComponent> InventoryComponent;
};
