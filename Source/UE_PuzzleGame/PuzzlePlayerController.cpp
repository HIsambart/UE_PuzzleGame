// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzlePlayerController.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/GameModeBase.h"
#include "EnhancedInputSubsystems.h"
#include "PuzzleGameModeBase.h"


void APuzzlePlayerController::BeginPlay()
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

void APuzzlePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	APuzzleGameModeBase* GameMode = Cast<APuzzleGameModeBase>(GetWorld()->GetAuthGameMode());

	if (Input && GameMode)
	{
		Input->BindAction(IaPause, ETriggerEvent::Triggered, GameMode, &APuzzleGameModeBase::PauseSwitch);
	}
}