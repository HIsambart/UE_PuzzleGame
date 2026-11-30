// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemKey.h"

#include "InventoryComponent.h"

// Sets default values
AItemKey::AItemKey()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	KeyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KeyMesh"));
	KeyMesh->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void AItemKey::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AItemKey::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AItemKey::Interact_Implementation(AActor* InteractingActor)
{
	UInventoryComponent* ActorInventory = UInventoryComponent::FindInventory(InteractingActor);

	if (ActorInventory)
	{
		ActorInventory->AddKey(ItemData, 1);
		Destroy();
	}
}
