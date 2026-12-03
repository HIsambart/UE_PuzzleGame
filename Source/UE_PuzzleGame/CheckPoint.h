// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SaveableActor.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "CheckPoint.generated.h"


UCLASS()
class UE_PUZZLEGAME_API ACheckPoint : public AActor, public ISaveableActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACheckPoint();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// ISaveable
	virtual void OnActorLoaded_Implementation() override;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trigger")
	UBoxComponent* CollisionComp;
	UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category = "Trigger")
	bool bWasTaked = false;
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep,const FHitResult& SweepResult);
};