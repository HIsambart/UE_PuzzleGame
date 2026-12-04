// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimInstance.generated.h"

class UCharacterMovementComponent;
class ACharacter;


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	bool bGrab = false;
	
protected:
	UPROPERTY(BlueprintReadOnly, Category = "References")
	TObjectPtr<ACharacter> PlayerCharacter;
	
	UPROPERTY(BlueprintReadOnly, Category = "References")
	TObjectPtr<UCharacterMovementComponent> MovementComponent;
	
	UPROPERTY(BlueprintReadOnly, Category = "References")
	float Speed = 0.f;
	
	UPROPERTY(BlueprintReadOnly, Category = "Condition")
	bool bShouldMove = false;
	
	UPROPERTY(BlueprintReadOnly, Category = "Condition")
	bool bIsInAir = false;
};
