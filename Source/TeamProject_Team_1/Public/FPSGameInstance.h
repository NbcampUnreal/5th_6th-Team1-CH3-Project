#pragma once

#include "CoreMinimal.h"
#include "FPSItemBase.h"
#include "FPSItemData.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "FPSGameInstance.generated.h"

class UInventorySaveItem;

USTRUCT(BlueprintType)
struct FStoredInventoryItem
{
	GENERATED_BODY()

	UPROPERTY()
	TSubclassOf<AFPSItemBase> ItemClass;

	UPROPERTY()
	FFPSItemData ItemData;

	UPROPERTY()
	FIntPoint Position;

	UPROPERTY()
	bool bIsRotated = false;
};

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
	int32 TotalMoney;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 CurrentLevelIndex;

	UFUNCTION(BlueprintCallable, Category = "GameData")
	void AddToScore(int32 Amount);

	UPROPERTY()
	TArray<UInventorySaveItem*> SavedInventory;

	UPROPERTY()
	float SavedWeight = 0.f;

	UPROPERTY()
	float SavedHP;

	UFUNCTION()
	void SaveHP(float HP);

	void ResetInventory();
};
