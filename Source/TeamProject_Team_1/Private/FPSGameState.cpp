// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameState.h"
#include "FPSGameInstance.h"
#include "FPSPlayerController.h"
#include "FPSHUD.h"
#include "InventoryComponent.h"
#include "BaseSpawnVolume.h"
#include "GameOverWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Components/AudioComponent.h"
#include "Blueprint/UserWidget.h"

AFPSGameState::AFPSGameState()
{
	Money = 0;
	CurrentLevelIndex = 0;
	MaxLevels = 3;
    BGMComponent = nullptr;
}

void AFPSGameState::BeginPlay()
{
	Super::BeginPlay();

    GameInstanceRef = Cast<UFPSGameInstance>(GetGameInstance());

	StartLevel();
}

int32 AFPSGameState::GetMoney() const
{
	return Money;
}

void AFPSGameState::AddToMoney(int32 Amount)
{
	Money += Amount;

    if (Money >= MissionMoney[CurrentLevelIndex])
    {
        APlayerController* GetPlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
        if (GetPlayerController)
        {
            AFPSPlayerController* PlayerControllerRef = Cast<AFPSPlayerController>(GetPlayerController);

            if (GameInstanceRef->CurrentLevelIndex < LevelMapNames.Num() - 1)
            {
                PlayerControllerRef->ShowLevelCompleteUI();
                StopBGM();

                FTimerHandle EndLevelTimerHandle;
                GetWorld()->GetTimerManager().SetTimer(
                    EndLevelTimerHandle,
                    this,
                    &AFPSGameState::EndLevel,
                    2.5f,
                    false
                );
            }
            else
            {
                PlayerControllerRef->ShowGameCompleteUI();
            }
        }
    }
}

void AFPSGameState::StartLevel()
{
    if (GameInstanceRef)
    {
         CurrentLevelIndex = GameInstanceRef->CurrentLevelIndex;
         Money = GameInstanceRef->TotalMoney;
    }

    PlayGameStartSound();
    PlayBGM(CurrentLevelIndex);
    StartTimer(TimerTime);
}

void AFPSGameState::EndLevel()
{
    GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
    OnTimerUpdated.Clear();

    if (!GameInstanceRef)
    {
        return;
    }

    if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (APlayerCharacter* Player = Cast<APlayerCharacter>(PC->GetPawn()))
        {
            GameInstanceRef->SaveHP(Player->HP);

            /*if (Player->InventoryComponent)
            {
                Player->InventoryComponent->SaveInventory();
            }*/
        }
    }

    GameInstanceRef->CurrentLevelIndex++;
    GameInstanceRef->AddToScore(Money);

    if (!GetWorld())
    {
        return;
    }

    if (GameInstanceRef->CurrentLevelIndex < LevelMapNames.Num())
    {
        FName NextLevel = LevelMapNames[GameInstanceRef->CurrentLevelIndex];

        UGameplayStatics::OpenLevel(GetWorld(), NextLevel);
    }
    else
    {
        GameInstanceRef->CurrentLevelIndex = 0;
        OnGameOver();
    }
}

void AFPSGameState::OnGameOver()
{
    if (!GameInstanceRef) return;

    OnTimerUpdated.Clear();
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
    if (!GetWorld()) return;
    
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

            StopBGM();
        }
    }
}

void AFPSGameState::PlayBGM(int32 LevelIndex)
{
    if (!GameBGM.IsValidIndex(LevelIndex)) return;
    
    USoundBase* SelectedBGM = GameBGM[LevelIndex];
    if (!SelectedBGM) return;

    if (BGMComponent && BGMComponent->IsPlaying())
    {
        return;
    }

    BGMComponent = UGameplayStatics::SpawnSound2D(GetWorld(), SelectedBGM, 0.1f, 1.f, 0.f, nullptr, true);
    if (BGMComponent)
    {
        BGMComponent->SetUISound(true);
        BGMComponent->FadeIn(5.f, 1.f, 0.f);
    }
}

void AFPSGameState::StopBGM()
{
    if (!BGMComponent) return;
    if (!BGMComponent->IsValidLowLevelFast() || BGMComponent->IsBeingDestroyed())
    {
        BGMComponent = nullptr;
        return;
    }

    if (BGMComponent->IsPlaying())
    {
        BGMComponent->FadeOut(1.0f, 0.0f);
    }
    else
    {
        BGMComponent->Stop();
    }

    BGMComponent = nullptr;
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

float AFPSGameState::GetLevelScale() const
{
    // 레벨이 높아질수록 적의 스폰 강도 증가
    return FMath::Clamp(1.0f + (CurrentLevelIndex * 0.3f), 1.0f, 3.0f);
}