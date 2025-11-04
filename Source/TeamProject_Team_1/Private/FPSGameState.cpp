// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameState.h"
#include "FPSGameInstance.h"
#include "FPSPlayerController.h"
#include "FPSHUD.h"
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
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        UFPSGameInstance* FPSGameInstance = Cast<UFPSGameInstance>(GameInstance);
        if (FPSGameInstance)
        {
            CurrentLevelIndex = FPSGameInstance->CurrentLevelIndex;
        }
    }

    PlayGameStartSound();

    StartTimer(TimerTime);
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

void AFPSGameState::PlayGameStartSound()
{
    if (GameStartSound)
    {
        UGameplayStatics::PlaySound2D(GetWorld(), GameStartSound, 1.f);
    }
}

void AFPSGameState::CountdownTick()
{
    if (RemainingTime > 0)
    {
        --RemainingTime;
        OnTimerUpdated.Broadcast(RemainingTime);
    }
    else
    {
        GetWorldTimerManager().ClearTimer(TimerHanlde_Countdown);
        OnTimerUpdated.Broadcast(0);

        if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
        {
            if (AFPSPlayerController* PC = Cast<AFPSPlayerController>(PlayerController))
            {
                PC->ShowGameOverUI();
            }
        }
    }
}

void AFPSGameState::StartTimer(int32 TotalTime)
{
    RemainingTime = TotalTime;
    GetWorldTimerManager().SetTimer(
        TimerHanlde_Countdown,
        this,
        &AFPSGameState::CountdownTick,
        1.f,
        true
    );
}