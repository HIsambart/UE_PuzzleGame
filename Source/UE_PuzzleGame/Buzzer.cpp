// Fill out your copyright notice in the Description page of Project Settings.


#include "Buzzer.h"
#include "Activatable.h"
#include "CableComponent.h"

// Sets default values
ABuzzer::ABuzzer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	BuzzerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuzzerMesh"));
	BuzzerMesh->SetupAttachment(Root);
	
	CableComp = CreateDefaultSubobject<UCableComponent>(TEXT("CableComp"));
	CableComp->SetupAttachment(Root);
	CableComp->EndLocation = FVector::ZeroVector;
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
		AttachCableEndToActor(ActivatableTarget, 
			ActivatableInterface->GetAttachment_Implementation()->GetFName());
		
		
		FColor LineColor = FColor::Green;
		
		FVector StartLocation = GetActorLocation() + FVector::UpVector * 10;
		FVector EndLocation = ActivatableInterface->GetAttachment_Implementation()->GetComponentLocation() + FVector::UpVector * 10;
		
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

void ABuzzer::AttachCableEndToActor(AActor* TargetActor, FName ComponentName)
{
	if (!CableComp || !TargetActor) return;

	CableComp->SetAttachEndTo(TargetActor, ComponentName);
}

