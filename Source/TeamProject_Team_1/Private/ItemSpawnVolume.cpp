#include "ItemSpawnVolume.h"
#include "Engine/DataTable.h"
#include "ItemSpawnData.h"
#include "Kismet/KismetMathLibrary.h"
#include "FPSItemBase.h"
#include "FPSGameState.h"

AItemSpawnVolume::AItemSpawnVolume()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AItemSpawnVolume::BeginPlay()
{
    Super::BeginPlay();

    if (AFPSGameState* GameState = GetWorld()->GetGameState<AFPSGameState>())
    {
        LevelScale = GameState->GetLevelScale();
    }
}

void AItemSpawnVolume::SpawnItemsFromTable()
{
    static const FString Context(TEXT("Item Spawn Context"));
    TArray<FItemSpawnData*> Rows;
    ItemSpawnDataTable->GetAllRows(Context, Rows);

    if (Rows.Num() == 0) return;

    int32 BaseCount = FMath::RandRange(2, 4);
    int32 SpawnCount = FMath::Clamp(FMath::RoundToInt(BaseCount * LevelScale), 2, 10);

    float TotalWeight = 0.f;
    for (const FItemSpawnData* Row : Rows)
    {
        if (Row) TotalWeight += Row->SpawnChance;
    }

    for (int32 i = 0; i < SpawnCount; ++i)
    {
        float RandomValue = FMath::FRandRange(0.f, TotalWeight);
        float Cumulative = 0.f;
        FItemSpawnData* SelectedRow = nullptr;

        for (FItemSpawnData* Row : Rows)
        {
            if (!Row) continue;

            Cumulative += Row->SpawnChance;
            if (RandomValue <= Cumulative)
            {
                SelectedRow = Row;
                break;
            }
        }

        if (SelectedRow && SelectedRow->ItemClass)
        {
            FVector SpawnPos = GetRandomPointInVolume();
            FRotator SpawnRot = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);

            //SpawnPos.Z = GetActorLocation().Z + 50.f;

            FActorSpawnParameters Params;
            Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

            GetWorld()->SpawnActor<AFPSItemBase>(
                SelectedRow->ItemClass,
                SpawnPos,
                SpawnRot,
                Params
            );
        }
    }
}
