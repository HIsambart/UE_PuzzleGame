// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Camera/CameraComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "PlayerAnimInstance.h"
#include "PlayerCharacter.generated.h"


class APS_Player;
class UInventoryComponent;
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

	// TOUTE LES ANIMATION MONTAGE
	// Les animations montagne permet d'assigné une animation ( montage )
	// qui peut être joueur de n'importe ou dans le code.
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Animation")
	TObjectPtr<UAnimMontage> GrabMontage = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Animation")
	TObjectPtr<UAnimMontage> ThrowMontage = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Animation")
	TObjectPtr<UAnimMontage> JumpMontage = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Animation")
	TObjectPtr<UAnimMontage> EndJumpMontage = nullptr;
	
	UFUNCTION()
	void OnGrabMomentNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload);
	
	UFUNCTION()
	void OnThrowMomentNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload);
	
	UFUNCTION()
	void OnJumpMomentNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload);
	
	void SetSpawnLocation(const FTransform& spawnLocation);
	
	UFUNCTION()
	void Respawn();
	
	//UFUNCTION()
	//void OnEndJumpMoment(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPayload);
	
protected:
	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsAiming = false;
	
	// UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Spawn")
	// FTransform SpawnTransform;
	
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerCharacter|Camera")
	UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, Category = "PlayerCharacter|Camera")
	TObjectPtr<UBoxComponent> Trigger;
	// UPROPERTY(VisibleAnywhere, Category = "PlayerCharacter|Camera")
	// TObjectPtr<UInventoryComponent> InventoryComponent;
	
	// INPUT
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
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Jump")
	float ForwardStrength = 500.f;
	UPROPERTY(EditAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Jump")
	float UpStrength = 300.f;
	UPROPERTY(VisibleAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	TArray<AActor*> TriggerActors;
	UPROPERTY(VisibleAnywhere, blueprintReadOnly, Category = "PlayerCharacter|Settings")
	TArray<AActor*> TriggerInteractableActors;
	
private:
	
	
	bool bIsRunning;
	bool bHaveGrabbableObject;
	bool bIsJumping = false;
	
	TObjectPtr<USceneComponent> GrabPosition;
	TObjectPtr<AActor> GrabTarget;
	
	TArray<AActor*> ActorInRange;
	
	APS_Player* PlayerState;
	
	virtual void PossessedBy(AController* NewController) override;
	
	void ToMove(const FInputActionValue& Value);
	void ToRun(const FInputActionValue& Value);
	void ToJump(const FInputActionValue& Value);
	// Methode de Unreal pour detecter quand le joueur touche le sol apres un saut
	virtual void Landed(const FHitResult& Hit) override;
	void ToInteract(const FInputActionValue& Value);
	void ToGrab(const FInputActionValue& Value);
	void Throw();
	void ToAim(const FInputActionValue& Value);
	void ToLook(const FInputActionValue& value);
	
	bool TraceFromCamera(float Range, FHitResult& OutHit);
	AActor* GetClosestInteractableActor();
	
	// Methode du KillZ que j'Override afin de faire ma propre methode
	virtual void FellOutOfWorld(const class UDamageType& dmgType) override;
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
	const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY()
	TObjectPtr<UPlayerAnimInstance> PlayerAnimInstance = nullptr;
	
	
	
	void DrawThrowPreview();
};
