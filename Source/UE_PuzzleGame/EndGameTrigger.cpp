// Fill out your copyright notice in the Description page of Project Settings.


#include "EndGameTrigger.h"

#include "PlayerCharacter.h"
#include "PuzzleSaveGameSubsystem.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AEndGameTrigger::AEndGameTrigger()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionComp = CreateDefaultSubobject<UBoxComponent>("CollisionComp");
}

// Called when the game starts or when spawned
void AEndGameTrigger::BeginPlay()
{
	Super::BeginPlay();
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AEndGameTrigger::OnTriggerBeginOverlap);

}

// Called every frame
void AEndGameTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEndGameTrigger::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep,const FHitResult& SweepResult)
{
	if (bWasTaked) return;
	
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor))
	{
		GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Red, "END GAME ! ");
		
		FTransform CheckpointTransform = GetActorTransform();
		CheckpointTransform.SetLocation(GetActorLocation());
	
		PlayerCharacter->SetSpawnLocation(CheckpointTransform);
		
		bWasTaked = true;
		
		if (UGameInstance* GameInstance = GetGameInstance())
		{
			if (UPuzzleSaveGameSubsystem* SaveGameInstance = GameInstance->GetSubsystem<UPuzzleSaveGameSubsystem>())
			{
				SaveGameInstance->SaveProgress();
			}
		}
		
		UGameplayStatics::OpenLevel(this, FName(TEXT("MainMenu")), true);
	}
}

void AEndGameTrigger::OnActorLoaded_Implementation()
{
	
}