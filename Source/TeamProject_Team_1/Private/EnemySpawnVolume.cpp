#include "EnemySpawnVolume.h"
#include "EnemyBase.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/DataTable.h"
#include "EnemyData.h"

AEnemySpawnVolume::AEnemySpawnVolume()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AEnemySpawnVolume::BeginPlay()
{
    Super::BeginPlay();

    if (EnemyDataTable)
    {
        SpawnEnemiesFromTable();
    }
}

void AEnemySpawnVolume::SpawnEnemiesFromTable()
{
    static const FString Context(TEXT("Enemy Spawn Context"));
    TArray<FEnemyData*> Rows;
    EnemyDataTable->GetAllRows(Context, Rows);

    for (FEnemyData* Row : Rows)
    {
        if (!Row || !Row->EnemyClass) continue;

        if (FMath::FRand() > Row->SpawnChance)
            continue;

        int32 SpawnCount = FMath::Clamp(FMath::RoundToInt(BaseSpawnCount * LevelScale), 1, 20);

        for (int32 i = 0; i < SpawnCount; ++i)
        {
            FVector SpawnPos = GetRandomPointInVolume();
            FRotator SpawnRot = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);

            AEnemyBase* SpawnedEnemy = GetWorld()->SpawnActor<AEnemyBase>(
                Row->EnemyClass,
                SpawnPos,
                SpawnRot
            );

        }
    }
}