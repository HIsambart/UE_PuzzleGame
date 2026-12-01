// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Grabbable.h"
#include "GameFramework/Actor.h"
#include "Crate.generated.h"

UCLASS()
class UE_PUZZLEGAME_API ACrate : public AActor, public IGrabbable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACrate();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// IGrabbable
	virtual void Grab_Implementation(AActor* InteractingActor, USkeletalMeshComponent* ParentTarget, FName BoneName) override;
	virtual void Throw_Implementation(AActor* InteractingActor, FVector Direction) override;
	
	virtual void FellOutOfWorld(const UDamageType& DmgType) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, Category = "Crate")
	TObjectPtr<UStaticMeshComponent> CrateMesh;
	
private:
	FTransform InitialTransform;
	
	UFUNCTION()
	void OnMeshHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
