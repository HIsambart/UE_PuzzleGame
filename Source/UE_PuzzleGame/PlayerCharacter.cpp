
#include "PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Grabbable.h"
#include "Interactable.h"
#include "PlayerAnimInstance.h"
#include "PuzzlePlayerState.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStaticsTypes.h"


APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 300.0f;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	GrabPosition = CreateDefaultSubobject<USceneComponent>(TEXT("GrabPosition"));
	GrabPosition->SetupAttachment(RootComponent);
	
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(RootComponent);
	Trigger->SetBoxExtent(FVector(50.f, 50.f, 50.f));
	Trigger->SetCollisionProfileName(TEXT("Trigger"));
	
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
	GetCharacterMovement()->JumpZVelocity = JumpZVelocity;
	JumpMaxHoldTime = 0.3f;
	GetCharacterMovement()->GravityScale = GravityScale;
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
	GetCharacterMovement()->JumpZVelocity = JumpZVelocity;
	JumpMaxHoldTime = 0.3f;
	GetCharacterMovement()->GravityScale = GravityScale;
	
	if (GetMesh()) { PlayerAnimInstance = Cast<UPlayerAnimInstance>(GetMesh()->GetAnimInstance()); }
	
	// Set les event d'animation
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		if (UAnimInstance* AnimInst = MeshComp->GetAnimInstance())
		{
			AnimInst->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &APlayerCharacter::OnGrabMomentNotify);
			AnimInst->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &APlayerCharacter::OnThrowMomentNotify);
			AnimInst->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &APlayerCharacter::OnJumpMomentNotify);
		}
	}
	
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::OnTriggerBeginOverlap);
	Trigger->OnComponentEndOverlap.AddDynamic(this, &APlayerCharacter::OnTriggerEndOverlap);
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	PlayerState = GetPlayerState<APuzzlePlayerState>();
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bIsAiming)
	{
		const FVector CurrentPos = Camera->GetRelativeLocation();
		const FVector NewPos = FMath::VInterpTo(CurrentPos, FVector(150.0f, 90.0f, .0f), DeltaTime, 10.f);

		Camera->SetRelativeLocation(NewPos);

		if (bHaveGrabbableObject)
		{
			DrawThrowPreview();
		}
	}
	else
	{
		const FVector CurrentPos = Camera->GetRelativeLocation();
		const FVector NewPos = FMath::VInterpTo(CurrentPos, FVector(0.f, 0.f, 0.f), DeltaTime, 10.f);

		Camera->SetRelativeLocation(NewPos);
	}
	
	AActor* ClosestActor = GetClosestInteractableActor();
	for (auto InteractableActor : TriggerInteractableActors)
	{
		if (IInteractable* ActorInteractable = Cast<IInteractable>(InteractableActor))
		{
			if (InteractableActor == ClosestActor)
			{
				ActorInteractable->SetPromptVisible_Implementation(this, true);
			}
			else
			{
				ActorInteractable->SetPromptVisible_Implementation(this, false);
			}
		}
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Blue, "Initializ input");

		Input->BindAction(IaMove, ETriggerEvent::Triggered, this, &APlayerCharacter::ToMove);
		Input->BindAction(IaRun, ETriggerEvent::Triggered, this, &APlayerCharacter::ToRun);
		Input->BindAction(IaJump, ETriggerEvent::Triggered, this, &APlayerCharacter::ToJump);
		Input->BindAction(IaInteract, ETriggerEvent::Triggered, this, &APlayerCharacter::ToInteract);
		Input->BindAction(IaGrab, ETriggerEvent::Triggered, this, &APlayerCharacter::ToGrab);
		Input->BindAction(IaAim, ETriggerEvent::Triggered, this, &APlayerCharacter::ToAim);
		Input->BindAction(IaLook, ETriggerEvent::Triggered, this, &APlayerCharacter::ToLook);
	}
}

void APlayerCharacter::ToMove(const FInputActionValue& Value)
{
	if (bIsJumping) return;
	GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Yellow, "Move");
	
	const FVector2D Move = Value.Get<FVector2D>();

	if (Controller)
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw,0.f);
		
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		AddMovementInput(Forward, Move.X);
		AddMovementInput(Right, Move.Y);
	}
}

void APlayerCharacter::ToRun(const FInputActionValue& Value)
{
	const bool isRunning = Value.Get<bool>();
	bIsRunning = isRunning;

	if (Controller)
	{
		if (isRunning)
		{
			GEngine->AddOnScreenDebugMessage(2, 1.0f, FColor::Yellow, "Start Running");
			
			GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(2, 1.0f, FColor::Yellow, "Stop Running");
			
			GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		}
	}
}

void APlayerCharacter::ToJump(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(3, 1.0f, FColor::Yellow, "Jump");
	
	if (!bIsJumping)
	{
		PlayAnimMontage(JumpMontage);
		bIsJumping= true;
	}
}

void APlayerCharacter::OnJumpMomentNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload)
{
	if (NotifyName == ("JumpMoment"))
	{
		FVector LaunchVelocity = GetActorForwardVector() * ForwardStrength;
		LaunchVelocity.Z = UpStrength;

		LaunchCharacter(LaunchVelocity, true, true);
	}
}

void APlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	PlayAnimMontage(EndJumpMontage);
	bIsJumping = false;
}

void APlayerCharacter::ToInteract(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(4, 1.0f, FColor::Yellow, "Interact");
	
	AActor* ClosestActor = GetClosestInteractableActor();
	
	if (IInteractable* ActorInteractable = Cast<IInteractable>(ClosestActor))
	{
		ActorInteractable->Interact_Implementation(this);
	}
}

void APlayerCharacter::ToGrab(const FInputActionValue& Value)
{
	if (bIsJumping) return;
	
	if (bHaveGrabbableObject)
	{
		Throw();
		return;
	}
	
	if (!bIsAiming) return;
	
	PlayAnimMontage(GrabMontage);
}

void APlayerCharacter::OnGrabMomentNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload)
{
	
    if (NotifyName == FName("GrabMoment"))
    {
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
}

void APlayerCharacter::Throw()
{
	if (!GrabTarget) return;
	
	float ThrowStrength = bIsAiming ? ThrowForce : 0.f;
	
	// Seulement drop si il vise pas
	if (ThrowStrength == 0.f)
	{
		if (IGrabbable* Grabbable = Cast<IGrabbable>(GrabTarget))
		{
			Grabbable->Throw_Implementation(GrabTarget, (Camera->GetForwardVector() + FVector::UpVector * .5f) * ThrowStrength);
			bHaveGrabbableObject = false;
		}
		return;
	}
	PlayAnimMontage(ThrowMontage);
}

void APlayerCharacter::SetSpawnLocation(const FTransform& spawnLocation)
{
	if (PlayerState) PlayerState->SpawnTransform = spawnLocation;
}

void APlayerCharacter::Respawn()
{
	UWorld* World = GetWorld();
	AController* PlayerController = GetController();
	if (!World || !PlayerController){ return; }

	if (GrabTarget)
	{
		if (IGrabbable* Grabbable = Cast<IGrabbable>(GrabTarget))
		{
			Grabbable->Throw_Implementation(GrabTarget, (Camera->GetForwardVector() + FVector::UpVector * .5f) * 0.f);
			bHaveGrabbableObject = false;
		}
	}

	if (AGameModeBase* GM = World->GetAuthGameMode())
	{
		PlayerController->UnPossess();
		GM->RestartPlayerAtTransform(PlayerController, PlayerState->SpawnTransform);
		Destroy();
	}
}

void APlayerCharacter::FellOutOfWorld(const class UDamageType& dmgType)
{
	GEngine->AddOnScreenDebugMessage(4, 5.0f, FColor::Yellow, "Respawn");

	Respawn();
};

void APlayerCharacter::OnThrowMomentNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload)
{
	if (NotifyName == FName("ThrowMoment"))
	{
		if (IGrabbable* Grabbable = Cast<IGrabbable>(GrabTarget))
		{
			Grabbable->Throw_Implementation(GrabTarget, (Camera->GetForwardVector() + FVector::UpVector * .5f) * ThrowForce);
			bHaveGrabbableObject = false;
		}
	}
	
}

void APlayerCharacter::ToAim(const FInputActionValue& Value)
{
	bIsAiming = Value.Get<bool>();
	
	if (bIsAiming)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, "Aim");
		GetCharacterMovement()->bOrientRotationToMovement = false;
		bUseControllerRotationYaw = true;
		
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, "StopAim");
		GetCharacterMovement()->bOrientRotationToMovement = true;
		bUseControllerRotationYaw = false;
	}
}

void APlayerCharacter::ToLook(const FInputActionValue& value)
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

void APlayerCharacter::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Yellow, "TriggerActorIn");
	
	TriggerActors.Add(OtherActor);
	
	if (IInteractable* ActorInteractable = Cast<IInteractable>(OtherActor))
	{
		TriggerInteractableActors.Add(OtherActor);
	}
}

void APlayerCharacter::OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Yellow, "TriggerActorOut");
	
	if (TriggerActors.Contains(OtherActor))
	{
		TriggerActors.Remove(OtherActor);
	}
	
	if (TriggerInteractableActors.Contains(OtherActor))
	{
		TriggerInteractableActors.Remove(OtherActor);
		if (IInteractable* ActorInteractable = Cast<IInteractable>(OtherActor))
		{
			ActorInteractable->SetPromptVisible_Implementation(this, false);
		}
	}
}

AActor* APlayerCharacter::GetClosestInteractableActor()
{
	float MinDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;
	
	for (AActor* Actor : TriggerInteractableActors)
	{
		float Distance = FVector::Dist(GetActorLocation(), Actor->GetActorLocation());

		if (Distance < MinDistance)
		{
			MinDistance = Distance;
			ClosestActor = Actor;
		}
	}
	
	return ClosestActor;
}

void APlayerCharacter::DrawThrowPreview()
{
	if (!bHaveGrabbableObject || !bIsAiming || !GrabTarget || !GetWorld())
	{
		return;
	}

	const FVector StartPos = GrabTarget->GetActorLocation();
	const FVector LaunchVelocity = (Camera->GetForwardVector() + FVector::UpVector * .5f) * ThrowForce;

	FPredictProjectilePathParams Params(
		10.f,                  // Rayon approximatif de l'objet
		StartPos,
		LaunchVelocity,
		2.0f,                  // Durée max simulée en secondes
		ECC_Visibility,        // Canal de collision testé
		this                   // Acteur à ignorer
	);
	Params.bTraceWithCollision = true;
	Params.SimFrequency = 20.f;

	FPredictProjectilePathResult Result;
	const bool bHit = UGameplayStatics::PredictProjectilePath(GetWorld(), Params, Result);

	for (int32 i = 0; i < Result.PathData.Num() - 1; ++i)
	{
		const FVector P0 = Result.PathData[i].Location;
		const FVector P1 = Result.PathData[i + 1].Location;
		DrawDebugLine(GetWorld(), P0, P1, FColor::Cyan, false, -1.f, 0, 2.5f);
	}

	if (bHit)
	{
		DrawDebugSphere(GetWorld(), Result.HitResult.ImpactPoint, 14.f, 12, FColor::Orange, false, -1.f, 0, 2.f);
	}
}