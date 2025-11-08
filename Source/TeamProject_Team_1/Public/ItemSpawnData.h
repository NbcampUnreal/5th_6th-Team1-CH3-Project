#pragma once

#include "CoreMinimal.h"
#include "FPSItemBase.h"
#include "ItemSpawnData.generated.h"

USTRUCT(BlueprintType)
struct TEAMPROJECT_TEAM_1_API FItemSpawnData: public FTableRowBase
{
	GENERATED_BODY();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSubclassOf<AFPSItemBase> ItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float SpawnChance;
};
