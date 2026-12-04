// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Activatable.h"
#include "SaveableActor.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"


UCLASS()
class UE_PUZZLEGAME_API ADoor : public AActor, public IActivatable, public ISaveableActor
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
	virtual bool GetState_Implementation() override;
	virtual USceneComponent* GetAttachment_Implementation() override;
	
	// ISaveableActor
	virtual void OnActorLoaded_Implementation() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(SaveGame, EditAnywhere, Category = "Door|Settings")
	bool bIsOpen = false;
	UPROPERTY(EditAnywhere, Category = "Door|Settings")
	float OpenAngle = -90.f;
	UPROPERTY(EditAnywhere, Category = "Door|Settings")
	float OpenSpeed = 3.f;
	UPROPERTY(VisibleAnywhere, Category = "Door|Settings")
	float CurrentYaw = 0.f;
	
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<USceneComponent> Hinge;
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<UStaticMeshComponent> PillarMesh;
	UPROPERTY(VisibleAnywhere, Category = "Door|Components")
	TObjectPtr<USceneComponent> Attachment;
};
