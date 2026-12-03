// Fill out your copyright notice in the Description page of Project Settings.

#include "Crate.h"
#include "Interactable.h"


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
	
	InitialTransform = GetActorTransform();
	
	CrateMesh->OnComponentHit.AddDynamic(this, &ACrate::OnMeshHit);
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

void ACrate::OnActorLoaded_Implementation()
{
	SetActorTransform(SavedCrateTransform, false, nullptr, ETeleportType::TeleportPhysics);
}

void ACrate::PrepareSaveData()
{
	SavedCrateTransform = GetActorTransform();
}

void ACrate::OnMeshHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (IInteractable* InteractableActor = Cast<IInteractable>(OtherActor))
	{
		InteractableActor->Interact_Implementation(this);
	}
}

void ACrate::FellOutOfWorld(const UDamageType& DmgType)
{
	SetActorTransform(InitialTransform, false, nullptr, ETeleportType::TeleportPhysics);

	if (UPrimitiveComponent* Root = Cast<UPrimitiveComponent>(GetRootComponent()))
	{
		Root->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Root->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	}
}