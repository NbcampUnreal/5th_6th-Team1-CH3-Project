#include "ItemSpawnVolume.h"
#include "Engine/StaticMeshActor.h"
#include "Kismet/KismetMathLibrary.h"

AItemSpawnVolume::AItemSpawnVolume()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AItemSpawnVolume::BeginPlay()
{
    Super::BeginPlay();

    if (ItemDataTable)
    {
        SpawnItemsFromTable();
    }
}

void AItemSpawnVolume::SpawnItemsFromTable()
{
    static const FString Context(TEXT("Item Spawn Context"));
    TArray<FFPSItemData*> Rows;
    ItemDataTable->GetAllRows(Context, Rows);

    if (Rows.Num() == 0) return;

    int32 SpawnCount = FMath::Clamp(FMath::RoundToInt(BaseSpawnCount * LevelScale), 1, 10);

    for (int32 i = 0; i < SpawnCount; ++i)
    {
        FFPSItemData* Row = Rows[FMath::RandRange(0, Rows.Num() - 1)];
        if (!Row || !Row->ItemMesh) continue;

        if (FMath::FRand() > SpawnChance)
            continue;

        FVector SpawnPos = GetRandomPointInVolume();
        FRotator SpawnRot = UKismetMathLibrary::RandomRotator(true);

        AStaticMeshActor* NewItem = GetWorld()->SpawnActor<AStaticMeshActor>(
            SpawnPos,
            SpawnRot
        );

        if (NewItem)
        {
            NewItem->GetStaticMeshComponent()->SetStaticMesh(Row->ItemMesh);
            NewItem->SetActorScale3D(FVector(0.8f));
            NewItem->SetActorLabel(Row->ItemID.ToString());
        }
    }
}
