#include "FPSItemBase.h"
#include "Components/SphereComponent.h"
#include "Components/BillboardComponent.h"

AFPSItemBase::AFPSItemBase()
{
	PrimaryActorTick.bCanEverTick = false;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComp"));
	SetRootComponent(Scene);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	Mesh->SetupAttachment(Scene);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    OuterSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OuterSphere"));
    OuterSphere->SetupAttachment(Scene);
    OuterSphere->SetSphereRadius(300.f);
    OuterSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OuterSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    OuterSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    InnerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InnerSphere"));
    InnerSphere->SetupAttachment(Scene);
    InnerSphere->SetSphereRadius(100.f);
    InnerSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InnerSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    InnerSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    OuterIcon = CreateDefaultSubobject<UBillboardComponent>(TEXT("OuterIcon"));
    OuterIcon->SetupAttachment(OuterSphere);
    OuterIcon->SetHiddenInGame(true);

    InnerIcon = CreateDefaultSubobject<UBillboardComponent>(TEXT("InnerIcon"));
    InnerIcon->SetupAttachment(InnerSphere);
    InnerIcon->SetHiddenInGame(true);
}

void AFPSItemBase::BeginPlay()
{
	Super::BeginPlay();
	
    OuterSphere->OnComponentBeginOverlap.AddDynamic(this, &AFPSItemBase::OnOuterSphereOverlapBegin);
    OuterSphere->OnComponentEndOverlap.AddDynamic(this, &AFPSItemBase::OnOuterSphereOverlapEnd);

    InnerSphere->OnComponentBeginOverlap.AddDynamic(this, &AFPSItemBase::OnInnerSphereOverlapBegin);
    InnerSphere->OnComponentEndOverlap.AddDynamic(this, &AFPSItemBase::OnInnerSphereOverlapEnd);

    LoadItemData();

}

void AFPSItemBase::OnOuterSphereOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        OuterIcon->SetHiddenInGame(false);
    }
}

void AFPSItemBase::OnOuterSphereOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        OuterIcon->SetHiddenInGame(true);
    }
}

void AFPSItemBase::OnInnerSphereOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        OuterIcon->SetHiddenInGame(true);
        OuterIcon->SetVisibility(false);

        InnerIcon->SetHiddenInGame(false);
        InnerIcon->SetVisibility(true);
    }
}

void AFPSItemBase::OnInnerSphereOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        // InnerSphere에서 나왔지만 OuterSphere에는 여전히 있는지 확인
        if (OuterSphere->IsOverlappingActor(OtherActor))
        {
            OuterIcon->SetHiddenInGame(false);
            OuterIcon->SetVisibility(true);
        }

        InnerIcon->SetHiddenInGame(true);
        InnerIcon->SetVisibility(false);
    }
}

void AFPSItemBase::LoadItemData()
{
    if (!ItemDataTable || ItemRowName.IsNone())
    {
        UE_LOG(LogTemp, Warning, TEXT("ItemDataTable or ItemRowName not set for %s"), *GetName());
        return;
    }

    FFPSItemData* Data = ItemDataTable->FindRow<FFPSItemData>(ItemRowName, TEXT(""));
    if (Data)
    {
        ItemData = *Data;

        Dimensions = ItemData.Dimensions;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to find Item Row: %s"), *ItemRowName.ToString());
    }
}

void AFPSItemBase::Interact(AActor* Interactor)
{
    //각 아이템에서 구현
}

FIntPoint AFPSItemBase::GetDimensions() const
{
    return Dimensions;
}



