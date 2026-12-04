// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PuzzleGameModeBase.generated.h"


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API APuzzleGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void StartPlay() override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void PauseTheGame();
	
	UFUNCTION(BlueprintImplementableEvent)
	void ResumeTheGame();
	
	UFUNCTION(BlueprintImplementableEvent,BlueprintCallable)
	void PauseSwitch();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	bool bIsPaused = false;
	
};
