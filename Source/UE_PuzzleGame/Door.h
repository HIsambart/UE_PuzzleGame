// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Activatable.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

UCLASS()
class UE_PUZZLEGAME_API ADoor : public AActor, public IActivatable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADoor();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// IActivatable
	virtual void Activate_Implementation(AActor* InteractingActor) override;
	virtual void Disable_Implementation(AActor* InteractingActor) override;
	virtual void Invert_Implementation(AActor* InteractingActor) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	bool bIsOpen = false;
	float OpenAngle = 90.f;
	float OpenSpeed = 3.f;
	float CurrentYaw = 0.f;
	TObjectPtr<USceneComponent> Hinge;
};
