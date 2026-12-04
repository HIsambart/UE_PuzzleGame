// Fill out your copyright notice in the Description page of Project Settings.


#include "PC_PlayerController.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/GameModeBase.h"
#include "EnhancedInputSubsystems.h"
#include "PuzzleGameModeBase.h"


void APC_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsLocalController())
	{
		return;
	}
	if (!DefaultMappingContext)
	{
		UE_LOGFMT(LogTemp, Error, "{0} : DefaultMappingContext nonassigné", GetName());
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>
	(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}

void APC_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	APuzzleGameModeBase* GameMode = Cast<APuzzleGameModeBase>(GetWorld()->GetAuthGameMode());

	if (Input && GameMode)
	{
		Input->BindAction(IaPause, ETriggerEvent::Triggered, GameMode, &APuzzleGameModeBase::PauseSwitch);
	}
}

// void APC_PlayerController::SetupInputComponent()
// {
// 	Super::SetupInputComponent();
// 	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
// 	if (!Input)
// 	{
// 		UE_LOGFMT(LogTemp, Error, "{0} : pasd'EnhancedInputComponent", GetName());
// 		return;
// 	}
// 	else
// 	{
// 		UE_LOGFMT(LogTemp, Error, "{0} : QuickSaveAction nonassignée", GetName());
// 	}
// }