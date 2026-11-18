#include "Camera/CameraComponent.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/SpringArmComponent.h"
#include "PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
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
}

void APlayerCharacter::Grab(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(5, 1.0f, FColor::Yellow, "Grab");
}

void APlayerCharacter::Throw(const FInputActionValue& Value)
{
	
}

void APlayerCharacter::Aim(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(6, 1.0f, FColor::Yellow, "Aim");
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

