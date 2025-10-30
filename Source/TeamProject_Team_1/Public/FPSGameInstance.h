#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "FPSGameInstance.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API UFPSGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	static UFPSGameInstance* Get(UObject* WorldContextObject)
	{
		return Cast<UFPSGameInstance>(
			UGameplayStatics::GetGameInstance(WorldContextObject)
		);
	}

	UFPSGameInstance();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 TotalScore;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 CurrentLevelIndex;

	UFUNCTION(BlueprintCallable, Category = "GameData")
	void AddToScore(int32 Amount);
};
