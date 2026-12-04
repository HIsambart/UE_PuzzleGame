// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PuzzleSaveGameSubsystem.generated.h"

class UPuzzleSaveGame;


/**
 * 
 */
UCLASS()
class UE_PUZZLEGAME_API UPuzzleSaveGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	// Appelée une fois, à la création de la GameInstance
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	void SaveProgress();
	void LoadProgress();
	void ApplyPendingLoad();
	void SaveLevelState();
	void ApplyLevelState();
	UFUNCTION(BlueprintCallable, Category = "PuzzleSaveGameSubsystem")
	void DeleteSave();
	void ConvertSave();
	
private:
	// UPROPERTY : sans lui, le garbage collector détruirait l'objet
	UPROPERTY()
	TObjectPtr<UPuzzleSaveGame> CurrentSave;
	// Vrai entre F9 et le moment où le nouveau niveau est prêt : "une sauvegarde attend d'être appliquée"
	bool bPendingLoad = false;
	
	void WriteToDisk();
	
	UFUNCTION()
	FString GetCurrentLevelName();
	
	UFUNCTION()
	void HandleSaveCompleted(const FString& SlotName, const int32 UserIndex, bool bSuccess);
};
