// Fill out your copyright notice in the Description page of Project Settings.


#include "Door.h"


// Sets default values
ADoor::ADoor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge"));
	Hinge->SetupAttachment(Root);
	
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(Hinge);
	
	PillarMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PillarMesh"));
	PillarMesh->SetupAttachment(Root);
	
	Attachment = CreateDefaultSubobject<USceneComponent>(TEXT("Attachment"));
	Attachment->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Rapproche CurrentYaw de sa cible un peu plus à chaque frame
	const float TargetYaw = bIsOpen ? OpenAngle : 0.f;
	
	// Interpolation de rotation avec un smooth à l'arrêt
	CurrentYaw = FMath::FInterpTo(CurrentYaw, TargetYaw, DeltaTime, OpenSpeed);
	
	// FRotator(Pitch, Yaw, Roll) : on tourne autour de Z
	Hinge->SetRelativeRotation(FRotator(0.f, CurrentYaw, 0.f));
}

void ADoor::Activate_Implementation(AActor* InteractingActor)
{
	bIsOpen = true;
}

void ADoor::Disable_Implementation(AActor* InteractingActor)
{
	bIsOpen = false;
}

void ADoor::Invert_Implementation(AActor* InteractingActor)
{
	bIsOpen = !bIsOpen;
}

bool ADoor::GetState_Implementation()
{
	return bIsOpen;
}

USceneComponent* ADoor::GetAttachment_Implementation()
{
	return Attachment;
}

void ADoor::OnActorLoaded_Implementation()
{
	CurrentYaw = bIsOpen ? OpenAngle : 0.f;
	
	if (bIsOpen)
	{
		Hinge->SetRelativeRotation(FRotator(0.f, OpenAngle, 0.f));
	}
}