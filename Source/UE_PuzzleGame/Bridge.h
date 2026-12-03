// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Activatable.h"
#include "SaveableActor.h"
#include "GameFramework/Actor.h"
#include "Bridge.generated.h"

UCLASS()
class UE_PUZZLEGAME_API ABridge : public AActor, public IActivatable, public ISaveableActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABridge();
	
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
	
	UPROPERTY(SaveGame, EditAnywhere, Category = "Bridge|Settings")
	bool bIsClose = false;
	UPROPERTY(EditAnywhere, Category = "Bridge|Settings")
	float CloseAngle = 0.f;
	UPROPERTY(EditAnywhere, Category = "Bridge|Settings")
	float CloseSpeed = 3.f;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Settings")
	float CurrentPitch = 45.f;
	
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<USceneComponent> FirstPartHinge;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<UStaticMeshComponent> FirstPartBridgeMesh;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<USceneComponent> SecondPartHinge;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<UStaticMeshComponent> SecondPartBridgeMesh;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<UStaticMeshComponent> PillarMesh;
	UPROPERTY(VisibleAnywhere, Category = "Bridge|Components")
	TObjectPtr<USceneComponent> Attachment;
};
