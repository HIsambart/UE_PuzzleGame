// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzleGameModeBase.h"
#include "PuzzleSaveGameSubsystem.h"
#include "Kismet/GameplayStatics.h"


void APuzzleGameModeBase::StartPlay()
{
	Super::StartPlay();
		
	if (UPuzzleSaveGameSubsystem* LabyrinthSaveSubsystem = GetGameInstance()->GetSubsystem<UPuzzleSaveGameSubsystem>())
	{
		LabyrinthSaveSubsystem->LoadProgress();
		
		LabyrinthSaveSubsystem->ApplyPendingLoad();
	}
}

// void APuzzleGameModeBase::PauseSwitch()
// {
// 	if (bIsPaused)
// 	{
// 		ResumeTheGame();
// 	}
// 	else
// 	{
// 		PauseTheGame();
// 	}
// }

// void APuzzleGameModeBase::PauseTheGame()
// {
// 	GEngine->AddOnScreenDebugMessage(-1,5,FColor::Green,TEXT("PauseTheGame"));
// 	if (UWorld* World = GetWorld())
// 	{
// 		bIsPaused = true;
// 		UGameplayStatics::SetGamePaused(World, true);
// 	}
// }

// void APuzzleGameModeBase::ResumeTheGame()
// {
// 	GEngine->AddOnScreenDebugMessage(-1,5,FColor::Green,TEXT("PauseTheGame"));
// 	
// 	GEngine->AddOnScreenDebugMessage(-1,5,FColor::Green,TEXT("PauseTheGame"));
// 	if (UWorld* World = GetWorld())
// 	{
// 		bIsPaused = false;
// 		UGameplayStatics::SetGamePaused(World, true);
// 	}
// }
