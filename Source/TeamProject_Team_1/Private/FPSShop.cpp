#include "FPSShop.h"
#include "PlayerCharacter.h"
#include "Components/BoxComponent.h"

// Sets default values
AFPSShop::AFPSShop()
{
	PrimaryActorTick.bCanEverTick = false;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	Mesh -> SetupAttachment(Scene);

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(Scene);
}

void AFPSShop::OnShopOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor))
	{
		Player->bIsInShopArea = true;
	}
}

void AFPSShop::OnShopOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor))
	{
		Player->bIsInShopArea = false;
	}
}

// Called when the game starts or when spawned
void AFPSShop::BeginPlay()
{
	Super::BeginPlay();

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AFPSShop::OnShopOverlapBegin);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &AFPSShop::OnShopOverlapEnd);
	
}

