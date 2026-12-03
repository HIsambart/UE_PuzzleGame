// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzleSaveGameSubsystem.h"

#include "Crate.h"
#include "PuzzleSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "InventoryComponent.h"
#include "EngineUtils.h"
#include "JsonObjectConverter.h"
#include "PS_Player.h"
#include "SaveableActor.h"
#include "GameFramework/Character.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "Logging/StructuredLog.h"


// Permet que les variables ne soient pas lu par tout le projet
// Un Namespace sans nom limite leur portée au .cpp courant
namespace
{
	// Un seul endroit où le nom du slot est écrit
	const FString SlotName = TEXT("LabyrinthGame");
	constexpr int32 UserIndex = 0; // Numero user, utilisé par les consoles, 0 sur PC
}

void UPuzzleSaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	// 1. Une sauvegarde existe : on la relit
	if (UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		CurrentSave = Cast<UPuzzleSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	}
	
	// 2. Pas de sauvegarde, ou fichier illisible : on part d'une sauvegarde vide
	if (!CurrentSave)
	{
		CurrentSave = Cast<UPuzzleSaveGame>(UGameplayStatics::CreateSaveGameObject(UPuzzleSaveGame::StaticClass()));
	}
}

void UPuzzleSaveGameSubsystem::WriteToDisk()
{	
	FAsyncSaveGameToSlotDelegate SavedDelegate;
	SavedDelegate.BindUObject(this, &UPuzzleSaveGameSubsystem::HandleSaveCompleted);

	UGameplayStatics::AsyncSaveGameToSlot(CurrentSave, SlotName, UserIndex, SavedDelegate);
}

void UPuzzleSaveGameSubsystem::HandleSaveCompleted(const FString& InSlotName, const int32 InUserIndex, bool bSuccess)
{
	if (bSuccess)
	{
		UE_LOGFMT(LogTemp, Log, "Sauvegarde asynchrone réussie pour le slot {0}", InSlotName);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, 
				FString::Printf(TEXT("Sauvegarde asynchrone réussie : %s"), *InSlotName));
		}
	}
	else
	{
		UE_LOGFMT(LogTemp, Error, "Échec de l'écriture asynchrone du slot {0}", InSlotName);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, 
				FString::Printf(TEXT("Échec de la sauvegarde asynchrone : %s"), *InSlotName));
		}
	}
}

// // Appelée par ALabyrinthGameMode::OnPlayerReachedExit, à la victoire.
// // Time est calculé par le GameState (GetElapsedTime, TP 4).
// // Renvoie true si c'est un nouveau record, pour le message du GameMode.
// bool UPuzzleSaveGameSubsystem::SubmitRunTime(float Time)
// {
// 	const bool bIsRecord = CurrentSave->BestTime <= 0.f || Time < CurrentSave->BestTime;
// 	if (bIsRecord)
// 	{
// 		CurrentSave->BestTime = Time;
// 		WriteToDisk();
// 	}
// 	return bIsRecord;
// }
//
// float UPuzzleSaveGameSubsystem::GetBestTime() const
// {
// 	return CurrentSave->BestTime;
// }

void UPuzzleSaveGameSubsystem::SaveProgress()
{
	// 1. Retrouver le joueur : le monde, puis son PlayerController, puis le pawn qu'il contrôle.
	// La forme "A ? B : nullptr" : si A est nul, on obtient nullptr au lieu de planter.
	UWorld* World = GetWorld();
	APlayerController* PlayerController = World ? World->GetFirstPlayerController() : nullptr;
	APawn* Pawn = PlayerController ? PlayerController->GetPawn() :nullptr;
	APS_Player* PlayerState = Pawn ? Cast<APS_Player>(Pawn->GetPlayerState()) :nullptr;
	
	if (!Pawn)
	{
		UE_LOGFMT(LogTemp, Error, "SaveProgress : pas de joueur à sauvegarder");
		return;
	}
	
	// // 2. Copier les valeurs dans l'objet de sauvegarde en mémoire (CurrentSave).
	// // On ne garde pas Megan elle-même (elle sera détruite avec le niveau),
	// // seulement les valeurs qui permettront de la replacer.
	// // Indique à F9 qu'une partie a déjà été sauvegardée 
	// CurrentSave->bHasProgress = true;
	// // true : retire le préfixe UEDPIE_0_ ajouté par l'éditeur.
	// // Au Play dans l'éditeur, le niveau joué est une copie nommée "UEDPIE_0_Labyrinthe" :
	// // sans ce true, OpenLevel chercherait un niveau qui n'existe pas.
	// CurrentSave->LevelName = FName(*UGameplayStatics::GetCurrentLevelName(World, true));
	// // Position, rotation et échelle de Megan, en une seule valeur
	// CurrentSave->PlayerTransform = Pawn->GetActorTransform();
	// // Direction de la caméra : elle appartient au PlayerController, pas à Megan (TD 1, 5.3)
	// CurrentSave->ControlRotation = PlayerController->GetControlRotation();
	//
	// // 3. Le temps écoulé, calculé par le GameState (TP 4)
	// if (const ALabyrinthGameState* GameState = World->GetGameState<ALabyrinthGameState>())
	// {
	// 	CurrentSave->ElapsedTime = GameState->GetElapsedTime();
	// }
	// // Les clés, trouvées où que soit l'inventaire (pawn ou PlayerState, TP 5).
	// // GetKeys renvoie une référence, mais le = fait une copie :
	// // la sauvegarde garde sa propre version des clés.
	// if (const UInventoryComponent* Inventory = UInventoryComponent::FindInventory(Pawn))
	// {
	// 	CurrentSave->Keys = Inventory->GetKeys();
	// }
	
	// 2. Sauvegarder la partie
	CurrentSave->bHasProgress = true;
	
	// 3. Sauvegarder le character
	CurrentSave->SavedCharacter.CharacterName = Pawn->GetFName();
	CurrentSave->SavedCharacter.PlayerSpawnTransform = PlayerState->SpawnTransform;
	CurrentSave->SavedCharacter.PlayerInventory = UInventoryComponent::FindInventory(Pawn)->GetInventory();
	
	// 4. Sauvegarder les Actor
	SaveLevelState();
	
	// 5. Seulement maintenant, écrire CurrentSave dans le fichier Labyrinth.sav (étape 2).
	// Jusqu'ici, rien n'a touché le disque.
	WriteToDisk();
	
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green,
			FString::Printf(TEXT("SAVE PROGESS")));
}

void UPuzzleSaveGameSubsystem::LoadProgress()
{
	bPendingLoad = false;

	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		UE_LOGFMT(LogTemp, Log, "LoadProgress : aucun fichier de sauvegarde trouvé sur le disque");
		return;
	}
	
	// On relit le disque : on veut la dernière sauvegarde, pas l'état en mémoire
	UPuzzleSaveGame* Loaded = Cast<UPuzzleSaveGame>(
		UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	
	// Pas de fichier, fichier illisible, ou seulement un record sans partie en cours
	if (!Loaded || !Loaded->bHasProgress)
	{
		UE_LOGFMT(LogTemp, Warning, "LoadProgress : aucune partie sauvegardée");
		return;
	}
	
	// La sauvegarde relue devient la sauvegarde courante
	CurrentSave = Loaded;
	
	// On ne peut pas l'appliquer tout de suite : le niveau va être détruit.
	// On note qu'elle est en attente, pour ApplyPendingLoad (3.5).
	bPendingLoad = true;
	
	// // Recharge un niveau neuf. Le subsystem, lui, survit : il retrouvera
	// // bPendingLoad quand le GameMode du nouveau niveau démarrera.
	// UGameplayStatics::OpenLevel(GetGameInstance(), CurrentSave->LevelName);
}

void UPuzzleSaveGameSubsystem::ApplyPendingLoad()
{
	// if (!bPendingLoad) return 0.0;
	if (!bPendingLoad || !CurrentSave || !CurrentSave->bHasProgress)
	{
		bPendingLoad = false;
		return;
	}
	
	ApplyLevelState();
	
	ACharacter* MyPlayer = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	MyPlayer->SetActorLocationAndRotation(CurrentSave->SavedCharacter.PlayerSpawnTransform.GetLocation(), 
		CurrentSave->SavedCharacter.PlayerSpawnTransform.GetRotation().Rotator());
	
	UWorld* World = GetWorld();
	APlayerController* PlayerController = World ? World->GetFirstPlayerController() : nullptr;
	APawn* Pawn = PlayerController ? PlayerController->GetPawn() :nullptr;
	
	UInventoryComponent::FindInventory(Pawn)->Inventory = CurrentSave->SavedCharacter.PlayerInventory;
	
	bPendingLoad = false;
	
	// if (APlayerState* PS = MyPlayer->GetPlayerState())
	// {
	// 	AMeganState* MS = Cast<AMeganState>(PS);
	// 	MS->Inventory->Keys = CurrentSave->Keys;
	// }	
	
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green,
			FString::Printf(TEXT("LOAD PROGESS")));
	
	// return CurrentSave->ElapsedTime;
}

void UPuzzleSaveGameSubsystem::SaveLevelState()
{
	CurrentSave->SavedActors.Reset();
	
	// Parcourt tous les acteurs du niveau
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		AActor* Actor = *It;
		if (!Actor->Implements<USaveableActor>())
		{
			continue;
		}
		
		if (ACrate* Crate = Cast<ACrate>(Actor))
		{
			Crate->PrepareSaveData();
		}
		
		FActorSaveData& Data = CurrentSave->SavedActors.AddDefaulted_GetRef();
		Data.ActorName = Actor->GetFName();
		
		// Acteur -> octets
		FMemoryWriter MemoryWriter(Data.ByteData);
		FObjectAndNameAsStringProxyArchive Archive(MemoryWriter, true);
		Archive.ArIsSaveGame = true;
		Actor->Serialize(Archive);
	}
}

void UPuzzleSaveGameSubsystem::ApplyLevelState()
{
	// On ne détruit pas d'acteur pendant qu'on parcourt la liste : on note, puis on détruit
	TArray<AActor*> ActorsToDestroy;
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		AActor* Actor = *It;
		if (!Actor->Implements<USaveableActor>())
		{
			continue;
		}
		const FName Name = Actor->GetFName();
		const FActorSaveData* Data = CurrentSave->SavedActors.FindByPredicate(
		[Name](const FActorSaveData& Entry) { return Entry.ActorName == Name; });
		
		if (!Data)
		{
			ActorsToDestroy.Add(Actor);
			continue;
		}
		
		// Octets -> acteur
		FMemoryReader MemoryReader(Data->ByteData);
		FObjectAndNameAsStringProxyArchive Archive(MemoryReader, true);
		Archive.ArIsSaveGame = true;
		Actor->Serialize(Archive);
		ISaveableActor::Execute_OnActorLoaded(Actor);
	}
	
	for (AActor* Actor : ActorsToDestroy)
	{
		Actor->Destroy();
	}
}

void UPuzzleSaveGameSubsystem::ConvertSave()
{
	FString JsonString;
	
	FJsonObjectConverter::UStructToJsonObjectString(UPuzzleSaveGame::StaticClass(), CurrentSave, JsonString);
    
	FString FilePath = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("SaveGames/SaveData.json"));
	FFileHelper::SaveStringToFile(JsonString, *FilePath);
    
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green,
	   FString::Printf(TEXT("CONVERT SAVE PROGESS : %s"), *FilePath));
}


