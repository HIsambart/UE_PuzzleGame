// Fill out your copyright notice in the Description page of Project Settings.


#include "CheckPoint.h"
#include "PlayerCharacter.h"
#include "PuzzleSaveGameSubsystem.h"
#include "Components/BoxComponent.h"


// Sets default values
ACheckPoint::ACheckPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionComp = CreateDefaultSubobject<UBoxComponent>("CollisionComp");
}

// Called when the game starts or when spawned
void ACheckPoint::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &ACheckPoint::OnTriggerBeginOverlap);
}

// Called every frame
void ACheckPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACheckPoint::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep,const FHitResult& SweepResult)
{
	if (bWasTaked) return;
	
	GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Yellow, "SetSpawn");

	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor))
	{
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
	}
}

void ACheckPoint::OnActorLoaded_Implementation()
{
	
}
