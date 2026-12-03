// Fill out your copyright notice in the Description page of Project Settings.


#include "Bridge.h"

// Sets default values
ABridge::ABridge()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	FirstPartHinge = CreateDefaultSubobject<USceneComponent>(TEXT("FirstPartHinge"));
	FirstPartHinge->SetupAttachment(Root);
	FirstPartBridgeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FirstPartBridgeMesh"));
	FirstPartBridgeMesh->SetupAttachment(FirstPartHinge);
	
	SecondPartHinge = CreateDefaultSubobject<USceneComponent>(TEXT("SecondPartHinge"));
	SecondPartHinge->SetupAttachment(Root);
	SecondPartBridgeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SecondPartBridgeMesh"));
	SecondPartBridgeMesh->SetupAttachment(SecondPartHinge);
	
	PillarMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PillarMesh"));
	PillarMesh->SetupAttachment(Root);
	
	Attachment = CreateDefaultSubobject<USceneComponent>(TEXT("Attachment"));
	Attachment->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ABridge::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABridge::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Rapproche CurrentYaw de sa cible un peu plus à chaque frame
	const float TargetPitch = bIsClose ? CloseAngle : 45.f;
	
	// Interpolation de rotation avec un smooth à l'arrêt
	CurrentPitch = FMath::FInterpTo(CurrentPitch, TargetPitch, DeltaTime, CloseSpeed);
	
	// FRotator(Pitch, Yaw, Roll) : on tourne autour de Z
	if (FirstPartHinge)
	{
		FRotator Rot = FirstPartHinge->GetRelativeRotation();
		Rot.Pitch = CurrentPitch;
		FirstPartHinge->SetRelativeRotation(Rot);
	}

	if (SecondPartHinge)
	{
		FRotator Rot = SecondPartHinge->GetRelativeRotation();
		Rot.Pitch = CurrentPitch;
		SecondPartHinge->SetRelativeRotation(Rot);
	}
}

void ABridge::Activate_Implementation(AActor* InteractingActor)
{
	bIsClose = true;
}

void ABridge::Disable_Implementation(AActor* InteractingActor)
{
	bIsClose = false;
}

void ABridge::Invert_Implementation(AActor* InteractingActor)
{
	bIsClose = !bIsClose;
}

bool ABridge::GetState_Implementation()
{
	return bIsClose;
}

USceneComponent* ABridge::GetAttachment_Implementation()
{
	return Attachment;
}

void ABridge::OnActorLoaded_Implementation()
{
	if (bIsClose)
	{
		if (FirstPartHinge)
		{
			FRotator Rot = FirstPartHinge->GetRelativeRotation();
			Rot.Pitch = CloseAngle;
			FirstPartHinge->SetRelativeRotation(Rot);
		}

		if (SecondPartHinge)
		{
			FRotator Rot = SecondPartHinge->GetRelativeRotation();
			Rot.Pitch = CloseAngle;
			SecondPartHinge->SetRelativeRotation(Rot);
		}
	}
}