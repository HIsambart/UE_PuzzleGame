// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzlePlayerState.h"
#include "InventoryComponent.h"


APuzzlePlayerState::APuzzlePlayerState()
{
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
}