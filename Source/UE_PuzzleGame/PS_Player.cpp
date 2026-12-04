// Fill out your copyright notice in the Description page of Project Settings.


#include "PS_Player.h"
#include "InventoryComponent.h"


APS_Player::APS_Player()
{
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
}