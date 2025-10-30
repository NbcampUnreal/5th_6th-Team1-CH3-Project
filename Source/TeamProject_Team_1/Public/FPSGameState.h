#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "FPSGameState.generated.h"


UCLASS()
class TEAMPROJECT_TEAM_1_API AFPSGameState : public AGameState
{
	GENERATED_BODY()
	
public:
	AFPSGameState();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Money")
	int32 Money;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 CurrentLevelIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 MaxLevels;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	TArray<FName> LevelMapNames;

	FTimerHandle LevelTimerHandle;
	FTimerHandle HUDUpdateTimerHandle;

	UFUNCTION(BlueprintPure, Category = "Money")
	int32 GetMoney() const;
	UFUNCTION(BlueprintCallable, Category = "Money")
	void AddToMoney(int32 Amount);
	
	void StartLevel();
	void EndLevel();
	void OnGameOver();
	void UpdateHUD();
};
