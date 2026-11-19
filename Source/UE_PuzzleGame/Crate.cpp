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
	
}

// Called every frame
void ACrate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ACrate::Grab_Implementation(AActor* InteractingActor, USkeletalMeshComponent* ParentTarget, FName BoneName)
{
	if (!ParentTarget) return;

	CrateMesh->SetSimulatePhysics(false);
	CrateMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	AttachToComponent(
		ParentTarget,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		BoneName
	);
}

void ACrate::Throw_Implementation(AActor* InteractingActor, FVector Direction)
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	CrateMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CrateMesh->SetSimulatePhysics(true);
	CrateMesh->AddImpulse(Direction, NAME_None, true);
}