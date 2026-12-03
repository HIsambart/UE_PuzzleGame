// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzleGameModeBase.h"
#include "PuzzleSaveGameSubsystem.h"


void APuzzleGameModeBase::StartPlay()
{
	Super::StartPlay();
		
	if (UPuzzleSaveGameSubsystem* LabyrinthSaveSubsystem = GetGameInstance()->GetSubsystem<UPuzzleSaveGameSubsystem>())
	{
		LabyrinthSaveSubsystem->LoadProgress();
		
		LabyrinthSaveSubsystem->ApplyPendingLoad();
	}
}
