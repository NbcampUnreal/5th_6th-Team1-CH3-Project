#pragma once

#include "CoreMinimal.h"
#include "BaseSpawnVolume.h"
#include "Engine/DataTable.h"
#include "FPSItemData.h"
#include "ItemSpawnVolume.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AItemSpawnVolume : public ABaseSpawnVolume
{
    GENERATED_BODY()

public:
    AItemSpawnVolume();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Spawn")
    UDataTable* ItemDataTable;

    UPROPERTY(EditAnywhere, Category = "Spawn")
    int32 BaseSpawnCount = 5;

    UPROPERTY(EditAnywhere, Category = "Spawn")
    float SpawnChance = 0.7f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    float LevelScale = 1.0f;

    void SpawnItemsFromTable();

public:
    void SetLevelScale(float Scale) { LevelScale = Scale; }
};
