#pragma once

#include "CoreMinimal.h"
#include "BaseSpawnVolume.h"
#include "Engine/DataTable.h"
#include "EnemyData.h"
#include "EnemySpawnVolume.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AEnemySpawnVolume : public ABaseSpawnVolume
{
    GENERATED_BODY()

public:
    AEnemySpawnVolume();

    void SetLevelScale(float InScale) { LevelScale = InScale; }
protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn|Data")
    UDataTable* EnemyDataTable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn|Balance")
    int32 BaseSpawnCount = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn|Balance")
    float LevelScale = 1.0f;

    void SpawnEnemiesFromTable();
};
