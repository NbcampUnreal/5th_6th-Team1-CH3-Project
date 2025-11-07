#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FPSGameState.generated.h"

class UFPSGameInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimerUpdated, int32, NewRemainingTime);

UCLASS()
class TEAMPROJECT_TEAM_1_API AFPSGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	AFPSGameState();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Money")
	int32 Money = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 CurrentLevelIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 MaxLevels;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	TArray<FName> LevelMapNames;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	TArray<int32> MissionMoney;

	void StartTimer(int32 TotalTime);

	int32 RemainingTime = 0;

	UPROPERTY(EditAnywhere, Category = "Timer")
	int32 TimerTime = 0;

	UPROPERTY()
	FOnTimerUpdated OnTimerUpdated;

	UFUNCTION(BlueprintPure, Category = "Money")
	int32 GetMoney() const;
	UFUNCTION(BlueprintCallable, Category = "Money")
	void AddToMoney(int32 Amount);
	
	void StartLevel();
	void EndLevel();
	void OnGameOver();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* GameStartSound;

	void PlayGameStartSound();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	TArray<USoundBase*> GameBGM;

	void PlayBGM(int32 LevelIndex);
	void StopBGM();

	UFPSGameInstance* GameInstanceRef;

	UFUNCTION(BlueprintCallable, Category = "Level")
	float GetLevelScale() const;
protected:
	FTimerHandle TimerHanlde_Countdown;

	void CountdownTick();

	UAudioComponent* BGMComponent;


};
