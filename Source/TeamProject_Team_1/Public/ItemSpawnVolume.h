#pragma once

#include "CoreMinimal.h"
#include "BaseSpawnVolume.h"
#include "Engine/DataTable.h"
#include "ItemSpawnData.h"
#include "ItemSpawnVolume.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AItemSpawnVolume : public ABaseSpawnVolume
{
    GENERATED_BODY()

public:
    AItemSpawnVolume();

    void SetLevelScale(float InScale) { LevelScale = InScale; }
    void SpawnItemsFromTable();
protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Spawn")
    UDataTable* ItemSpawnDataTable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    int32 BaseSpawnCount = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    float LevelScale = 1.0f;

};
