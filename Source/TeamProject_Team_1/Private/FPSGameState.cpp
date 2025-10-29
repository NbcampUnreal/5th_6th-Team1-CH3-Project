// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameState.h"
#include "FPSGameInstance.h"
#include "BaseSpawnVolume.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

AFPSGameState::AFPSGameState()
{
	Money = 0;
	CurrentLevelIndex = 0;
	MaxLevels = 1;

}

void AFPSGameState::BeginPlay()
{
	Super::BeginPlay();

	StartLevel();

    GetWorldTimerManager().SetTimer(
        HUDUpdateTimerHandle,
        this,
        &AFPSGameState::UpdateHUD,
        0.1f,
        true
    );
}

int32 AFPSGameState::GetMoney() const
{
	return Money;
}

void AFPSGameState::AddToMoney(int32 Amount)
{
	Money += Amount;
}

void AFPSGameState::StartLevel()
{

    /*if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (AFPSPlayerController* FPSPlayerController = Cast<AFPSPlayerController>(PlayerController))
        {
            FPSPlayerController->ShowGameHUD();
        }
    }*/

    if (UGameInstance* GameInstance = GetGameInstance())
    {
        UFPSGameInstance* FPSGameInstance = Cast<UFPSGameInstance>(GameInstance);
        if (FPSGameInstance)
        {
            CurrentLevelIndex = FPSGameInstance->CurrentLevelIndex;
        }
    }

    
}

void AFPSGameState::EndLevel()
{

    UFPSGameInstance* GI = UFPSGameInstance::Get(this);
    if (!GI) return;

    GI->TotalScore += Money;
    GI->CurrentLevelIndex++;

    if (GI->CurrentLevelIndex < LevelMapNames.Num())
    {
        FName NextLevel = LevelMapNames[GI->CurrentLevelIndex];
        UGameplayStatics::OpenLevel(GetWorld(), NextLevel);
    }
    else
    {
       
        OnGameOver();
    }
}

void AFPSGameState::OnGameOver()
{
    UFPSGameInstance* GI = UFPSGameInstance::Get(this);
    if (!GI) return;

}

void AFPSGameState::UpdateHUD()
{
}
