// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "PuzzleSaveGame.generated.h"

class UItemData;

/**
 *
 */
USTRUCT()
struct FCharacterSaveData
{
	GENERATED_BODY()
	
	UPROPERTY()
	FName CharacterName;
	UPROPERTY()
	FTransform PlayerSpawnTransform;
	UPROPERTY()
	TMap<UItemData*, int> PlayerInventory;
};

USTRUCT()
struct FActorSaveData
{
	GENERATED_BODY()
	
	UPROPERTY()
	FName ActorName;
	UPROPERTY()
	TArray<uint8> ByteData;
};

UCLASS()
class UE_PUZZLEGAME_API UPuzzleSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	bool bHasProgress = false;
	UPROPERTY()
	FName LevelName;
	UPROPERTY()
	FCharacterSaveData SavedCharacter;
	UPROPERTY()
	TArray<FActorSaveData> SavedActors;
};
