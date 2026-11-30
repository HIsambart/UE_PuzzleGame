// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerState.h"
#include "PS_Player.generated.h"


class UInventoryComponent;
/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API APS_Player : public APlayerState
{
	GENERATED_BODY()

public:
	APS_Player();

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "InventoryComponent", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInventoryComponent> InventoryComponent;
};
