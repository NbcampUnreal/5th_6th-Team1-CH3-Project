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

    SpawningBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
    SpawningBox->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Ignore);
}

void ABaseSpawnVolume::BeginPlay()
{
    Super::BeginPlay();
}

FVector ABaseSpawnVolume::GetRandomPointInVolume() const
{
    if (!SpawningBox) return GetActorLocation();

    FBoxSphereBounds Bounds = SpawningBox->Bounds;

    const FVector Min = Bounds.Origin - Bounds.BoxExtent;
    const FVector Max = Bounds.Origin + Bounds.BoxExtent;

    return FVector(
        FMath::FRandRange(Min.X, Max.X),
        FMath::FRandRange(Min.Y, Max.Y),
        FMath::FRandRange(115.f, 130.f)
    );
}
