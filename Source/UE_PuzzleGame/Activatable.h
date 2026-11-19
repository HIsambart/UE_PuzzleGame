// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Buzzer.h"
#include "UObject/Interface.h"
#include "Activatable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UActivatable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class UE_PUZZLEGAME_API IActivatable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Activatable")
	void Activate(AActor* InteractingActor);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Activatable")
	void Disable(AActor* InteractingActor);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Activatable")
	void Invert(AActor* InteractingActor);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Activatable")
	bool GetState();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Activatable")
	USceneComponent* GetAttachment();
};
