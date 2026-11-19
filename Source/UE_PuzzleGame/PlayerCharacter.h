// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Components/SphereComponent.h"
#include "PlayerCharacter.generated.h"


class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class UE_PUZZLEGAME_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Camera")
	USpringArmComponent* SpringArm;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Camera")
	UCameraComponent* Camera;
	
	// INPUT
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PlayerCharacter|Input", meta=(AllowPrivateAccess="true"))
	UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaMove = nullptr;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaRun = nullptr;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaJump = nullptr;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaInteract = nullptr;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaGrab = nullptr;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaAim = nullptr;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|InputAction")
	TObjectPtr<UInputAction> IaLook = nullptr;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<USphereComponent> CollisionSphere;
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Throw")
	float ThrowForce = 20.f;
private:
	void Move(const FInputActionValue& Value);
	void Run(const FInputActionValue& Value);
	void Jump(const FInputActionValue& Value);
	void Interact(const FInputActionValue& Value);
	void Grab(const FInputActionValue& Value);
	void Throw();
	void Aim(const FInputActionValue& Value);
	void Look(const FInputActionValue& value);
	
	bool TraceFromCamera(float Range, FHitResult& OutHit);
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool
	bFromSweep,const FHitResult& SweepResult);
	
	// UFUNCTION()
	// void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp,
	// 	AActor* OtherActor,
	// 	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	bool bIsAiming = false;
	bool bIsRunning;
	bool bHaveGrabbableObject;
	
	TObjectPtr<USceneComponent> GrabPosition;
	TObjectPtr<AActor> GrabTarget;
	
	TArray<AActor*> ActorInRange;
};
