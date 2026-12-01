// Fill out your copyright notice in the Description page of Project Settings.


#include "SecurityCamera.h"

#include "PlayerCharacter.h"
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
	
	Attachment = CreateDefaultSubobject<USceneComponent>(TEXT("Attachment"));
	Attachment->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ASecurityCamera::BeginPlay()
{
	Super::BeginPlay();
	
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASecurityCamera::OnTriggerBeginOverlap);
	Trigger->OnComponentEndOverlap.AddDynamic(this, &ASecurityCamera::OnTriggerEndOverlap);
}

void ASecurityCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CharacterTarget)
	{
		DetectionTimer += DeltaTime;

		if (DetectionTimer >= DetectionTime)
		{
			if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(CharacterTarget))
			{
				PlayerCharacter->Respawn();
			}
		}
	}
	else if (DetectionTimer > .0f)
	{
		DetectionTimer = .0f;
	}

	const float TargetPitch = bIsDisabled ? DisableAngle : 0.f;
	CurrentPitch = FMath::FInterpConstantTo(CurrentPitch, TargetPitch, DeltaTime, DisableSpeed);

	if (!bIsDisabled && bIsMoving)
	{
		const float TargetYaw = bMoveRight ? RotationMinMaxAngle.X : RotationMinMaxAngle.Y;
		CurrentYaw = FMath::FInterpConstantTo(CurrentYaw, TargetYaw, DeltaTime, RotationSpeed);

		if (FMath::IsNearlyEqual(CurrentYaw, TargetYaw, 0.05f))
		{
			CurrentYaw = TargetYaw;
			bMoveRight = !bMoveRight;
		}
	}

	FRotator NewRotation = Hinge->GetRelativeRotation();
	NewRotation.Pitch = CurrentPitch;
	NewRotation.Yaw = CurrentYaw;
	Hinge->SetRelativeRotation(NewRotation);

	if (!bIsDisabled && CharacterTarget)
	{
		const FVector StartLocation = GetActorLocation() + FVector::UpVector * 10.f;
		const FVector EndLocation = CharacterTarget->GetActorLocation();
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, 
			false, -1.0f, 0, 3.0f);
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
	return Attachment;
}