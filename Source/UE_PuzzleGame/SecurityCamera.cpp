// Fill out your copyright notice in the Description page of Project Settings.


#include "SecurityCamera.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"


// Sets default values
ASecurityCamera::ASecurityCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge"));
	Hinge->SetupAttachment(Root);
	
	SecurityCameraMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlateMesh"));
	SecurityCameraMesh->SetupAttachment(Hinge);
	
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Hinge);
	Trigger->SetBoxExtent(FVector(50.f, 50.f, 50.f));
	Trigger->SetRelativeLocation(FVector(25.f, 0.f, 0.f));
	Trigger->SetCollisionProfileName(TEXT("Trigger"));
}

// Called when the game starts or when spawned
void ASecurityCamera::BeginPlay()
{
	Super::BeginPlay();
	
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASecurityCamera::OnTriggerBeginOverlap);
	Trigger->OnComponentEndOverlap.AddDynamic(this, &ASecurityCamera::OnTriggerEndOverlap);
}

// Called every frame
void ASecurityCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsMoving)
	{
		// Rapproche CurrentYaw de sa cible un peu plus à chaque frame
		const float TargetYaw = bMoveRight ? MinAngle : MaxAngle;
	
		// Interpolation de rotation avec un smooth à l'arrêt
		CurrentYaw = FMath::FInterpConstantTo(CurrentYaw, TargetYaw, DeltaTime, RotationSpeed);
	
		// FRotator(Pitch, Yaw, Roll) : on tourne autour de Z
		Hinge->SetRelativeRotation(FRotator(0.f, CurrentYaw, 0.f));

		if (FMath::IsNearlyEqual(CurrentYaw, TargetYaw, 0.05f))
		{
			CurrentYaw = TargetYaw;
			bMoveRight = !bMoveRight;
		}
	}
	
	if (CharacterTarget && !bIsDisabled)
	{
		FVector StartLocation = GetActorLocation() + FVector::UpVector * 10;
		FVector EndLocation = CharacterTarget->GetActorLocation();
		FColor LineColor = FColor::Red;
		
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, LineColor, 
			false, -1.0, 0, 3.0f);
	}
}

void ASecurityCamera::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ACharacter* Character = Cast<ACharacter>(OtherActor))
	{
		CharacterTarget = Character;
	}
}

void ASecurityCamera::OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (ACharacter* Character = Cast<ACharacter>(OtherActor))
	{
		if (CharacterTarget == Character)
		{
			CharacterTarget = nullptr;
		}
	}
}

void ASecurityCamera::Activate_Implementation(AActor* InteractingActor)
{
	bIsDisabled = true;
}

void ASecurityCamera::Disable_Implementation(AActor* InteractingActor)
{
	bIsDisabled = false;
}

void ASecurityCamera::Invert_Implementation(AActor* InteractingActor)
{
	bIsDisabled = !bIsDisabled;
}

bool ASecurityCamera::GetState_Implementation()
{
	return bIsDisabled;
}

USceneComponent* ASecurityCamera::GetAttachment_Implementation()
{
	return Root;
}