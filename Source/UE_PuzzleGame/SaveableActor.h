// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SaveableActor.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class USaveableActor : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class UE_PUZZLEGAME_API ISaveableActor
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintNativeEvent, Category = "Save")
	void OnActorLoaded();
};
