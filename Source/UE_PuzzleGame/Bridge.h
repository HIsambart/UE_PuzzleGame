// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Activatable.h"
#include "GameFramework/Actor.h"
#include "Bridge.generated.h"

UCLASS()
class UE_PUZZLEGAME_API ABridge : public AActor, public IActivatable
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

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;	
	
	UPROPERTY(EditAnywhere, Category = "Bridge")
	bool bIsClose = false;
	UPROPERTY(EditAnywhere, Category = "Bridge")
	float CloseAngle = 0.f;
	UPROPERTY(EditAnywhere, Category = "Bridge")
	float CloseSpeed = 3.f;
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	float CurrentPitch = 0.f;
	
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	TObjectPtr<USceneComponent> FirstPartHinge;
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	TObjectPtr<UStaticMeshComponent> FirstPartBridgeMesh;
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	TObjectPtr<USceneComponent> SecondPartHinge;
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	TObjectPtr<UStaticMeshComponent> SecondPartBridgeMesh;
	UPROPERTY(VisibleAnywhere, Category = "Bridge")
	TObjectPtr<USceneComponent> Attachment;
};
