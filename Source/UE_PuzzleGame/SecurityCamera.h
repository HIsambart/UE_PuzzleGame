// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Activatable.h"
#include "SaveableActor.h"
#include "GameFramework/Actor.h"
#include "SecurityCamera.generated.h"

class UBoxComponent;

UCLASS()
class UE_PUZZLEGAME_API ASecurityCamera : public AActor, public IActivatable, public ISaveableActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASecurityCamera();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// IActivatable
	virtual void Activate_Implementation(AActor* InteractingActor) override;
	virtual void Disable_Implementation(AActor* InteractingActor) override;
	virtual void Invert_Implementation(AActor* InteractingActor) override;
	virtual bool GetState_Implementation() override;
	virtual USceneComponent* GetAttachment_Implementation() override;
	
	// ISaveable
	virtual void OnActorLoaded_Implementation() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Settings")
	float DetectionTime = 2.f;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Settings")
	float DetectionTimer = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Settings")
	FLinearColor BaseColor = FLinearColor(0.f, 0.f, 0.f, 1.f);
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Settings")
	FLinearColor DetectionColor = FLinearColor(1.f, 0.f, 0.f, 1.f);
	
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Movement")
	bool bIsMoving = true;
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Movement")
	FVector2D RotationMinMaxAngle = FVector2D(-45.f, 45.f);
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Movement")
	float RotationSpeed = 10.f;
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Movement")
	float DisableAngle = -75.f;
	UPROPERTY(EditAnywhere, Category = "SecurityCamera|Movement")
	float DisableSpeed = 3.f;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Movement")
	bool bMoveRight = true;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Movement")
	float CurrentYaw = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Movement")
	float CurrentPitch = 0.f;
	
	UPROPERTY(SaveGame, VisibleAnywhere, Category = "SecurityCamera|Detection")
	bool bIsDisabled = false;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Detection")
	TObjectPtr<ACharacter> CharacterTarget;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Detection")
	bool bIsCharacterDetected = false;
	
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Components")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Components")
	TObjectPtr<USceneComponent> Hinge;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Components")
	TObjectPtr<UStaticMeshComponent> SecurityCameraMesh;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Components")
	TObjectPtr<UStaticMeshComponent> TriggerMesh;
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Components")
	TObjectPtr<USceneComponent> Attachment;

private:
	UPROPERTY(VisibleAnywhere, Category = "SecurityCamera|Materials")
	TObjectPtr<UMaterialInstanceDynamic> MaterialTriggerMesh;
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
	const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
