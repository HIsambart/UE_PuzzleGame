// Fill out your copyright notice in the Description page of Project Settings.


#include "Buzzer.h"
#include "Activatable.h"

// Sets default values
ABuzzer::ABuzzer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	BuzzerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuzzerMesh"));
	BuzzerMesh->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ABuzzer::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABuzzer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (ActivatableTarget)
	{
		IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget);
		FColor LineColor = FColor::Green;
		
		FVector StartLocation = GetActorLocation();
		FVector EndLocation = ActivatableTarget->GetActorLocation();
	
		if (!ActivatableInterface->GetState_Implementation())
		{
			LineColor = FColor::Red;
		}
		
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, LineColor, 
			false, -1.0, 0, 3.0f);
	}
}

void ABuzzer::Interact_Implementation(AActor* InteractingActor)
{
	if (IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget))
	{
		ActivatableInterface->Invert_Implementation(InteractingActor);
	}
}

