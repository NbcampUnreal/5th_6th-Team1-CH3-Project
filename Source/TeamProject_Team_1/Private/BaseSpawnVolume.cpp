#include "BaseSpawnVolume.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

ABaseSpawnVolume::ABaseSpawnVolume()
{
    PrimaryActorTick.bCanEverTick = false;

    Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
    SetRootComponent(Scene);

    SpawningBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBox"));
    SpawningBox->SetupAttachment(Scene);
}

void ABaseSpawnVolume::BeginPlay()
{
    Super::BeginPlay();

    if (DefaultSpawnClass)
    {
        for (int32 i = 0; i < MaxSpawnCount; ++i)
        {
            SpawnObject(DefaultSpawnClass);
            CurrentSpawned++;
        }
    }
}

FVector ABaseSpawnVolume::GetRandomPointInVolume() const
{
    FVector BoxExtent = SpawningBox->GetScaledBoxExtent();
    FVector BoxOrigin = SpawningBox->GetComponentLocation();

    return BoxOrigin + FVector(
        FMath::FRandRange(-BoxExtent.X, BoxExtent.X),
        FMath::FRandRange(-BoxExtent.Y, BoxExtent.Y),
        FMath::FRandRange(-BoxExtent.Z, BoxExtent.Z)
    );
}

void ABaseSpawnVolume::SpawnObject(TSubclassOf<AActor> Class)
{
    if (!Class) return;

    GetWorld()->SpawnActor<AActor>(
        Class,
        GetRandomPointInVolume(),
        FRotator::ZeroRotator
    );
}