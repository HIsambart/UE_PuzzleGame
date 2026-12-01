// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "ItemKey.generated.h"

class UKeyData;
class UItemData;

UCLASS()
class UE_PUZZLEGAME_API AItemKey : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItemKey();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//IInteractable
	virtual void Interact_Implementation(AActor* InteractingActor) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "ItemKey|Settings")
	TObjectPtr<UKeyData> KeyData;
	
	UPROPERTY(VisibleAnywhere, Category = "ItemKey|Components")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "ItemKey|Components")
	TObjectPtr<UStaticMeshComponent> KeyMesh;
};
