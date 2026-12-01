// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemKey.h"

#include "InventoryComponent.h"
#include "KeyData.h"
#include "Runtime/UMG/Public/Components/WidgetComponent.h"

// Sets default values
AItemKey::AItemKey()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	KeyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KeyMesh"));
	KeyMesh->SetupAttachment(Root);
	
	WidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComp"));
	WidgetComp->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void AItemKey::BeginPlay()
{
	Super::BeginPlay();

	if (KeyData)
	{
		KeyMesh->SetStaticMesh(KeyData->Mesh);
		KeyMesh->SetMaterial(0, KeyData->Material);
	}
	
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
		ActorInventory->AddKey(KeyData, 1);
		Destroy();
	}
}

void AItemKey::SetPromptVisible_Implementation(AActor* InteractingActor, bool IsActive)
{
	WidgetComp->SetVisibility(IsActive);
}
