// Fill out your copyright notice in the Description page of Project Settings.


#include "DoorInventory.h"
#include "InventoryComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


ADoorInventory::ADoorInventory()
{
	PrimaryActorTick.bCanEverTick = true;
	
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
	
	WidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComp"));
	WidgetComp->SetupAttachment(Root);
}

// Called every frame
void ADoorInventory::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Widget Look at Camera
	if (WidgetComp->IsVisible())
	{
		APlayerCameraManager* CamManager = UGameplayStatics::GetPlayerCameraManager(this, 0);
		if (!CamManager || !WidgetComp)
		{
			return;
		}

		const FVector WidgetLocation = WidgetComp->GetComponentLocation();
		const FVector CameraLocation = CamManager->GetCameraLocation();

		FRotator LookRotation = UKismetMathLibrary::FindLookAtRotation(WidgetLocation, CameraLocation);
		LookRotation.Pitch = 0.f;
		LookRotation.Roll = 0.f;

		WidgetComp->SetWorldRotation(LookRotation);
	}
}

void ADoorInventory::Interact_Implementation(AActor* InteractingActor)
{
	if (bIsOpen) return;
	
	UInventoryComponent* ActorInventory = UInventoryComponent::FindInventory(InteractingActor);
	if (!ActorInventory) return;
	
	for (UItemData* ItemData : PrerequisitesItems)
	{
		if (!ActorInventory->Inventory.Contains(ItemData)) return;
	}
	
	for (UItemData* ItemData : PrerequisitesItems)
	{
		if (ActorInventory->Inventory.Contains(ItemData))
		{
			ActorInventory->Inventory.Remove(ItemData);
		}
	}
	
	bIsOpen = true;
}

void ADoorInventory::SetPromptVisible_Implementation(AActor* InteractingActor, bool IsActive)
{
	WidgetComp->SetVisibility(IsActive);
}
