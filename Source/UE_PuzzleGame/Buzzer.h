// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Buzzer.generated.h"

class UWidgetComponent;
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
	virtual void SetPromptVisible_Implementation(AActor* InteractingActor, bool IsActive) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "Buzzer|Settings")
	TObjectPtr<AActor> ActivatableTarget;
	UPROPERTY(EditAnywhere, Category = "Buzzer|Settings")
	float InteractCooldown = 1.f;
	UPROPERTY(EditAnywhere, Category = "Buzzer|Settings")
	FLinearColor ColorTargetIsActive = FLinearColor(0.f, 1.f, 0.f, 1.f);
	UPROPERTY(EditAnywhere, Category = "Buzzer|Settings")
	FLinearColor ColorTargetIsDisable = FLinearColor(1.f, 0.f, 0.f, 1.f);

	UPROPERTY(VisibleAnywhere, Category = "Buzzer|Component")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "Buzzer|Component")
	TObjectPtr<UStaticMeshComponent> BaseMesh;
	UPROPERTY(VisibleAnywhere, Category = "Buzzer|Component")
	TObjectPtr<UStaticMeshComponent> BuzzerMesh;
	UPROPERTY(VisibleAnywhere, Category = "Buzzer|Component")
    TObjectPtr<UCableComponent> CableComp;
	UPROPERTY(VisibleAnywhere, Category = "Buzzer|Components")
	TObjectPtr<UWidgetComponent> WidgetComp;
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Buzzer|Materials")
	TObjectPtr<UMaterialInstanceDynamic> MaterialCableMesh;
	
	float LastInteractTime = -1000.f;
	
	void AttachCableEndToActor(AActor* TargetActor, FName ComponentName);
};
