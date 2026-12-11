// Fill out your copyright notice in the Description page of Project Settings.


#include "PressurePlate.h"
#include "Activatable.h"
#include "CableComponent.h"
#include "Components/BoxComponent.h"


namespace
{
	// De combien la plaque s'enfonce, en cm
	constexpr float PressDepth = 3.0f;
}

// Sets default values
APressurePlate::APressurePlate()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	PlateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlateMesh"));
	PlateMesh->SetupAttachment(Root);
	
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);
	Trigger->SetBoxExtent(FVector(50.f, 50.f, 20.f));
	Trigger->SetRelativeLocation(FVector(0.f, 0.f, 20.f));
	Trigger->SetCollisionProfileName(TEXT("Trigger"));
	
	PillarMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PillarMesh"));
	PillarMesh->SetupAttachment(Root);
	
	CableComp = CreateDefaultSubobject<UCableComponent>(TEXT("CableComp"));
	CableComp->SetupAttachment(Root);
	CableComp->EndLocation = FVector::ZeroVector;
}

// Called when the game starts or when spawned
void APressurePlate::BeginPlay()
{
	Super::BeginPlay();
	
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APressurePlate::OnTriggerBeginOverlap);
	Trigger->OnComponentEndOverlap.AddDynamic(this, &APressurePlate::OnTriggerEndOverlap);
	
	MaterialCableMesh = CableComp->CreateDynamicMaterialInstance(0, CableComp->GetMaterial(0));
}

// Called every frame
void APressurePlate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	const float TargetZ = bIsPressed ? -PressDepth : 0.f;
	CurrentPressZ = FMath::FInterpTo(CurrentPressZ, TargetZ, DeltaTime, PressSpeed);
	PlateMesh->SetRelativeLocation(FVector(0.f, 0.f, CurrentPressZ));
	
	if (ActivatableTarget)
	{
		if (IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget))
		{
			AttachCableEndToActor(ActivatableTarget, 
			ActivatableInterface->GetAttachment_Implementation()->GetFName());
		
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
			
			if (bIsPressed)
			{
				if (!ActivatableInterface->GetState_Implementation())
				{
					ActivatableInterface->Activate_Implementation(this);
				}
			}
		}
	}
}

void APressurePlate::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UpdatePressure();
}

void APressurePlate::OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UpdatePressure();
}

float APressurePlate::ComputeMassOnPlate() const
{
	TArray<UPrimitiveComponent*> Overlapping;
	Trigger->GetOverlappingComponents(Overlapping);
	float TotalMass = 0.f;
	
	for (const UPrimitiveComponent* Component : Overlapping)
	{
		if (Component && Component->IsSimulatingPhysics())
		{
			TotalMass += Component->GetMass();
		}
	}
	
	return TotalMass;
}

void APressurePlate::UpdatePressure()
{
	CurrentMassKg = ComputeMassOnPlate();
	const bool bShouldBePressed = CurrentMassKg >= RequiredMassKg;
	
	if (bShouldBePressed == bIsPressed)
	{
		return;
	}
	
	bIsPressed = bShouldBePressed;
	
	if (ActivatableTarget)
	{
		if (bIsPressed)
		{
			if (IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget))
			{
				ActivatableInterface->Activate_Implementation(this);
			}
		}
		else
		{
			if (IActivatable* ActivatableInterface = Cast<IActivatable>(ActivatableTarget))
			{
				ActivatableInterface->Disable_Implementation(this);
			}
		}
	}
}

void APressurePlate::AttachCableEndToActor(AActor* TargetActor, FName ComponentName)
{
	if (!CableComp || !TargetActor) return;

	CableComp->SetAttachEndTo(TargetActor, ComponentName);
}