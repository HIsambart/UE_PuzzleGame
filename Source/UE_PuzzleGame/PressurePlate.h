// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PressurePlate.generated.h"

class UCableComponent;
class UBoxComponent;
class UStaticMeshComponent;
class ADoorHandler;


UCLASS()
class UE_PUZZLEGAME_API APressurePlate : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APressurePlate();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditInstanceOnly, Category = "PressurePlate|Settings")
	TObjectPtr<AActor> ActivatableTarget;
	UPROPERTY(EditAnywhere, Category = "PressurePlate|Settings", meta = (ClampMin = "0", Units = "kg"))
	float RequiredMassKg = 30.f;
	UPROPERTY(EditAnywhere, Category = "PressurePlate|Settings")
	float PressSpeed = 3.f;
	UPROPERTY(EditAnywhere, Category = "PressurePlate|Settings")
	FLinearColor ColorTargetIsActive = FLinearColor(0.f, 1.f, 0.f, 1.f);
	UPROPERTY(EditAnywhere, Category = "PressurePlate|Settings")
	FLinearColor ColorTargetIsDisable = FLinearColor(1.f, 0.f, 0.f, 1.f);
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Settings")
	bool bIsPressed = false;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Settings")
	float CurrentMassKg = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Settings")
	float CurrentPressZ = 0.f;
	
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Component")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Component")
	TObjectPtr<UStaticMeshComponent> PlateMesh;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Component")
	TObjectPtr<UBoxComponent> Trigger;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Component")
	TObjectPtr<UStaticMeshComponent> PillarMesh;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Component")
	TObjectPtr<UCableComponent> CableComp;

private:
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate|Materials")
	TObjectPtr<UMaterialInstanceDynamic> MaterialCableMesh;
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
	const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	void UpdatePressure();
	float ComputeMassOnPlate() const;
	
	void AttachCableEndToActor(AActor* TargetActor, FName ComponentName);
};
