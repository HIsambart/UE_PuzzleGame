// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "PlayerCharacter.generated.h"


class UBoxComponent;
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
	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Camera")
	UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, Category = "PlayerCharacter|Camera")
	TObjectPtr<UBoxComponent> Trigger;
	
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
	
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	float WalkSpeed = 300.f;
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	float RunSpeed = 600.f;
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	float CrouchSpeed = 150.f;
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	float JumpZVelocity = 420.f;
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	float GravityScale = 2.f;
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	float ThrowForce = 2000.f;
	UPROPERTY(VisibleAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	TArray<AActor*> TriggerActors;
	UPROPERTY(VisibleAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	TArray<AActor*> TriggerInteractableActors;
	
private:
	bool bIsAiming = false;
	bool bIsRunning;
	bool bHaveGrabbableObject;
	
	TObjectPtr<USceneComponent> GrabPosition;
	TObjectPtr<AActor> GrabTarget;
	
	TArray<AActor*> ActorInRange;
	
	void ToMove(const FInputActionValue& Value);
	void ToRun(const FInputActionValue& Value);
	void ToJump(const FInputActionValue& Value);
	void ToInteract(const FInputActionValue& Value);
	void ToGrab(const FInputActionValue& Value);
	void Throw();
	void ToAim(const FInputActionValue& Value);
	void ToLook(const FInputActionValue& value);
	
	bool TraceFromCamera(float Range, FHitResult& OutHit);
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
	const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	void DrawThrowPreview();
};
