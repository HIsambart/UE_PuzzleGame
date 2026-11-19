// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Buzzer.generated.h"

class UCableComponent;
class IActivatable;

UCLASS()
class UE_PUZZLEGAME_API ABuzzer : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABuzzer();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//IInteractable
	virtual void Interact_Implementation(AActor* InteractingActor) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "Buzzer")
	TObjectPtr<AActor> ActivatableTarget;

	UPROPERTY(VisibleAnywhere, Category = "Buzzer")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "Buzzer")
	TObjectPtr<UStaticMeshComponent> BuzzerMesh;
	UPROPERTY(VisibleAnywhere, Category = "Buzzer")
    TObjectPtr<UCableComponent> CableComp;
	
private:
	void AttachCableEndToActor(AActor* TargetActor, FName ComponentName);

};
