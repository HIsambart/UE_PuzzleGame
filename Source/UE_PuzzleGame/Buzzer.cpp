// Fill out your copyright notice in the Description page of Project Settings.


#include "Buzzer.h"
#include "Activatable.h"
#include "CableComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ABuzzer::ABuzzer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(Root);
	
	BuzzerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuzzerMesh"));
	BuzzerMesh->SetupAttachment(Root);
	
	CableComp = CreateDefaultSubobject<UCableComponent>(TEXT("CableComp"));
	CableComp->SetupAttachment(Root);
	CableComp->EndLocation = FVector::ZeroVector;
	
	WidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComp"));
	WidgetComp->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ABuzzer::BeginPlay()
{
	Super::BeginPlay();
	
	MaterialCableMesh = CableComp->CreateDynamicMaterialInstance(0, CableComp->GetMaterial(0));
}

// Called every frame
void ABuzzer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (ActivatableTarget)
	{
		if (IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget))
		{
			AttachCableEndToActor(ActivatableTarget, ActivatableInterface->GetAttachment_Implementation()->GetFName());
		
			if (ActivatableInterface->GetState_Implementation())
			{
				if (MaterialCableMesh) MaterialCableMesh->SetVectorParameterValue(FName("Base_Color"), ColorTargetIsActive);
			}
			else
			{
				if (MaterialCableMesh) MaterialCableMesh->SetVectorParameterValue(FName("Base_Color"), ColorTargetIsDisable);
			}
		
			const float Distance = FVector::Dist(CableComp->GetComponentLocation(), ActivatableInterface->GetAttachment_Implementation()->GetComponentLocation());
			CableComp->CableLength = Distance * .75f;
		
			if (MaterialCableMesh) MaterialCableMesh->SetScalarParameterValue(FName("Cable_Length"), Distance * .75f);
		}
	}
	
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

void ABuzzer::Interact_Implementation(AActor* InteractingActor)
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	if (CurrentTime - LastInteractTime < InteractCooldown) return;
	
	LastInteractTime = CurrentTime;
	
	if (IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget))
	{
		ActivatableInterface->Invert_Implementation(this);
	}
}

void ABuzzer::SetPromptVisible_Implementation(AActor* InteractingActor, bool IsActive)
{
	WidgetComp->SetVisibility(IsActive);
}

void ABuzzer::AttachCableEndToActor(AActor* TargetActor, FName ComponentName)
{
	if (!CableComp || !TargetActor) return;

	CableComp->SetAttachEndTo(TargetActor, ComponentName);
}

