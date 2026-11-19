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
	
	UPROPERTY(EditAnywhere, Category = "PressurePlate", meta = (ClampMin = "0", Units = "kg"))
	float RequiredMassKg = 30.f;
	
	UPROPERTY(EditInstanceOnly, Category = "PressurePlate")
	TObjectPtr<AActor> ActivatableTarget;
	UPROPERTY(VisibleInstanceOnly, Category = "PressurePlate")
	bool bIsPressed = false;
	UPROPERTY(VisibleInstanceOnly, Category = "PressurePlate")
	float CurrentMassKg = 0.f;
	
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate")
	TObjectPtr<UStaticMeshComponent> PlateMesh;
	UPROPERTY(VisibleAnywhere, Category = "PressurePlate")
	TObjectPtr<UBoxComponent> Trigger;

private:
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
	const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	void UpdatePressure();
	float ComputeMassOnPlate() const;
};
