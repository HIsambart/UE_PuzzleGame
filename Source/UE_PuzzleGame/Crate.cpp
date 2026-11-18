// Fill out your copyright notice in the Description page of Project Settings.


#include "Crate.h"

// Sets default values
ACrate::ACrate()
{
	PrimaryActorTick.bCanEverTick = true;

	CrateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RootCrateMesh"));
	SetRootComponent(CrateMesh);
	CrateMesh->SetSimulatePhysics(true);
}

// Called when the game starts or when spawned
void ACrate::BeginPlay()
{
	Super::BeginPlay();

	if (Test)
	{
		USceneComponent* TargetComp = Test->GetRootComponent();

		if (TargetComp)
		{
			Grab_Implementation(this, TargetComp);
			Throw_Implementation(this, FVector::ForwardVector * 500);
		}
	}
}

// Called every frame
void ACrate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ACrate::Grab_Implementation(AActor* InteractingActor, USceneComponent* ParentTarget)
{
	if (!ParentTarget) return;

	CrateMesh->SetSimulatePhysics(false);
	CrateMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	AttachToComponent(ParentTarget, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}

void ACrate::Throw_Implementation(AActor* InteractingActor, FVector Direction)
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	SetActorLocation(FVector::UpVector * 500);
	CrateMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CrateMesh->SetSimulatePhysics(true);
	CrateMesh->AddImpulse(Direction, NAME_None, true);
}