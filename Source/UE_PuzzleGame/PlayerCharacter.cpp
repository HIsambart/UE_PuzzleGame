#include "PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Grabbable.h"
#include "Interactable.h"
#include "GameFramework/CharacterMovementComponent.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	// instancitation du SrpingArm component
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 300.0f;
	
	// Instanciation de la Camera 
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	GrabPosition = CreateDefaultSubobject<USceneComponent>(TEXT("GrabPosition"));
	GrabPosition->SetupAttachment(RootComponent);
	
	// CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	// CollisionSphere->SetupAttachment(RootComponent);
	// CollisionSphere->SetSphereRadius(125);
	
	// CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::OnTriggerBeginOverlap);
	// CollisionSphere->OnComponentEndOverlap.AddDynamic(this, &APlayerCharacter::OnTriggerEndOverlap);
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	// Récupérer le contrôleur du joueur pour activer l'Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		// Initializé le Mapping context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("Mapping Context ajoute avec succes !"));
			}
		}
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Blue, "Initializ input");

		Input->BindAction(IaMove, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		Input->BindAction(IaRun, ETriggerEvent::Triggered, this, &APlayerCharacter::Run);
		Input->BindAction(IaJump, ETriggerEvent::Triggered, this, &APlayerCharacter::Jump);
		Input->BindAction(IaInteract, ETriggerEvent::Triggered, this, &APlayerCharacter::Interact);
		Input->BindAction(IaGrab, ETriggerEvent::Triggered, this, &APlayerCharacter::Grab);
		Input->BindAction(IaAim, ETriggerEvent::Triggered, this, &APlayerCharacter::Aim);
		Input->BindAction(IaLook, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
	}
	
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	//UE_LOGFMT(LogTemp, Warning, "{value}", value.Get<FVector2D>().ToString());
	const FVector2D Move = Value.Get<FVector2D>();
	GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Yellow, "Move");

	if (Controller)
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw,0.f);
		
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		AddMovementInput(Forward, Move.X);
		AddMovementInput(Right, Move.Y);
	}
}

void APlayerCharacter::Run(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(2, 1.0f, FColor::Yellow, "Run");
}

void APlayerCharacter::Jump(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(3, 1.0f, FColor::Yellow, "Jump");
	ACharacter::Jump();
}

void APlayerCharacter::Interact(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(4, 1.0f, FColor::Yellow, "Interact");
	FHitResult Hit;
	TraceFromCamera(5,Hit);
}

void APlayerCharacter::Grab(const FInputActionValue& Value)
{
	
	if (bHaveGrabbableObject)
	{
		Throw();
		return;
	}
	if (!bIsAiming) return;
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Black, "Grab");
	FHitResult hit;
	TraceFromCamera(1000,hit);
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Black, hit.Location.ToString());
	
	AActor* HitActor = hit.GetActor();
	if (IGrabbable* Grabbable = Cast<IGrabbable>(HitActor) )
	{
		// Vérifie que le bone (ou socket) existe sur le SkeletalMeshComponent
		if (GetMesh()->GetBoneIndex("hand_r"))
		{
			Grabbable->Grab_Implementation(HitActor, GetMesh(), FName(TEXT("hand_r")));
			
			GrabTarget = HitActor;
			bHaveGrabbableObject = true;
		}		
	}	
}

void APlayerCharacter::Throw()
{
	if (!GrabTarget) return;
	
	float ThrowStrengh = 0.f;
	if (bIsAiming){ ThrowStrengh = ThrowForce;}
	
	if (IGrabbable* Grabbable = Cast<IGrabbable>(GrabTarget))
	{
		Grabbable->Throw_Implementation(GrabTarget, Camera->GetForwardVector() * ThrowStrengh);
		bHaveGrabbableObject = false;
	}
	
}

void APlayerCharacter::Aim(const FInputActionValue& Value)
{
	if (!bIsAiming)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, "Aim");
		bIsAiming = true;
		Camera->SetRelativeLocation(FVector(150.0f, 90.0f, 120.0f));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, "StopAim");
		bIsAiming = false;
		Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	}
}

void APlayerCharacter::Look(const FInputActionValue& value)
{
	GEngine->AddOnScreenDebugMessage(6, 1.0f, FColor::Yellow, "Look");
	const FVector2D LookAxisVector = value.Get<FVector2D>();
	if (Controller)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(-LookAxisVector.Y);
	}
}

bool APlayerCharacter::TraceFromCamera(float Range, FHitResult& OutHit)
{
	if (!Camera || !SpringArm)
	{
		return false;
	}
	
	const FVector Start = Camera->GetComponentLocation();
	const float TraceLength = SpringArm->TargetArmLength + Range;
	const FVector End = Start + Camera->GetForwardVector() * TraceLength;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	
	const bool bHit = GetWorld()->LineTraceSingleByChannel(OutHit, Start,End, ECC_Visibility, Params);
	DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Green :FColor::Red, false, 1.f);
	return bHit;
}


void APlayerCharacter::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, 
	AActor* OtherActor, UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex, bool bFromSweep, 
	const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange, "EnterCollsion");

	if (OtherActor->Implements<UInteractable>())
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange, "Collide With interactor");
	}
}

// void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp,
// 		AActor* OtherActor,
// 		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
// {
// 	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange, "ExitCollision");
// }

