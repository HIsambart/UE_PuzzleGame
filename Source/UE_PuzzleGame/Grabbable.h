// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Grabbable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UGrabbable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class UE_PUZZLEGAME_API IGrabbable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Grabbable")
	void Grab(AActor* InteractingActor, USkeletalMeshComponent* ParentTarget, FName BoneName);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Grabbable")
	void Throw(AActor* InteractingActor, FVector Direction);
};
