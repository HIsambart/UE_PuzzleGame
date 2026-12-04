// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"
#include "PC_PlayerController.generated.h"


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API APC_PlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetMenu(bool Open);
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Menu")
	bool bMenuIsOpen = false;
	
protected:
	virtual void BeginPlay() override;
	// virtual void SetupInputComponent() override;
	virtual void SetupInputComponent() override;
	
	
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerController|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> DefaultMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PlayerController|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> IaPause;
};
