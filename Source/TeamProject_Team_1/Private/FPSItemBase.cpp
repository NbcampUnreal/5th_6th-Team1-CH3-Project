#include "FPSItemBase.h"
#include "PlayerCharacter.h"
#include "FPSPlayerController.h"
#include "InventoryComponent.h"
#include "InventoryGridWidget.h"
#include "InventoryWidget.h"
#include "FPSHUD.h"
#include "NotificationType.h"
#include "Components/SphereComponent.h"
#include "Components/BillboardComponent.h"

AFPSItemBase::AFPSItemBase()
{
	PrimaryActorTick.bCanEverTick = false;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComp"));
	SetRootComponent(Scene);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
    Mesh->SetupAttachment(Scene);
	Mesh->SetCollisionProfileName(TEXT("IgnoreOnlyPawn"));

    OuterSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OuterSphere"));
    OuterSphere->SetupAttachment(Scene);
    OuterSphere->SetSphereRadius(400.f);
    OuterSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OuterSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    OuterSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    InnerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InnerSphere"));
    InnerSphere->SetupAttachment(Scene);
    InnerSphere->SetSphereRadius(200.f);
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

}

void AFPSItemBase::UseItem(APlayerCharacter* Player)
{

}

void AFPSItemBase::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    LoadItemData();
}

void AFPSItemBase::OnOuterSphereOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        if (OtherActor->ActorHasTag(TEXT("Player")))
        {
            OuterIcon->SetHiddenInGame(false);
        }
    }
}

void AFPSItemBase::OnOuterSphereOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        if (OtherActor->ActorHasTag(TEXT("Player")))
        {
            OuterIcon->SetHiddenInGame(true);
        }
    }
}

void AFPSItemBase::OnInnerSphereOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        if (OtherActor->ActorHasTag(TEXT("Player")))
        {
            bPlayerInRange = true;
        
            OuterIcon->SetHiddenInGame(true);
            OuterIcon->SetVisibility(false);

            InnerIcon->SetHiddenInGame(false);
            InnerIcon->SetVisibility(true);
        }
    }
}

void AFPSItemBase::OnInnerSphereOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        if (OtherActor->ActorHasTag(TEXT("Player")))
        {
            bPlayerInRange = false;
        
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
}

void AFPSItemBase::LoadItemData()
{
    if (!ItemDataHandle.DataTable || ItemDataHandle.RowName.IsNone())
    {
        UE_LOG(LogTemp, Warning, TEXT("Invalid ItemDataHandle for %s"), *GetName());
        return;
    }

    const FFPSItemData* Data = ItemDataHandle.GetRow<FFPSItemData>(TEXT("LoadItemData"));
    if (Data)
    {
        ItemData = *Data;
        Dimensions = ItemData.Dimensions;

        if (ItemData.ItemMesh)
        {
            Mesh->SetStaticMesh(ItemData.ItemMesh);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("No mesh assigned for %s"), *ItemDataHandle.RowName.ToString());
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to find Item Row: %s"), *ItemDataHandle.RowName.ToString());
    }
}

void AFPSItemBase::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    LoadItemData();
}


void AFPSItemBase::Interact_Implementation(APlayerCharacter* Player)
{
    if (!bPlayerInRange) return;

    if (Player && Player->InventoryComponent)
    {
        Player->InventoryComponent->InventoryGridWidgetRef->Dropped = false;

        if (Player->InventoryComponent->TryAddItem(this))
        {
            if (Player->PlayerControllerRef && Player->PlayerControllerRef->HUDWidgetRef)
            {
                Player->PlayerControllerRef->HUDWidgetRef->ShowItemNotification(this, ENotificationType::Get);
            }
            
            Destroy();
        }
        else
        {
            if (Player->PlayerControllerRef && Player->PlayerControllerRef->HUDWidgetRef)
            {
                Player->PlayerControllerRef->HUDWidgetRef->ShowItemNotification(this, ENotificationType::NoSpace);
            }
        }
    }
}

FIntPoint AFPSItemBase::GetDimensions() const
{
    if (!IsRotated)
    {
        return Dimensions;
    }
    else
    {
        return FIntPoint(Dimensions.Y, Dimensions.X);
    }
    
}

UTexture2D* AFPSItemBase::GetRotatedIcon()
{
    return RotatedIcon;
}

bool AFPSItemBase::GetIsRotated()
{
    return IsRotated;
}

void AFPSItemBase::RotateItem()
{
    if (IsRotated)
    {
        IsRotated = false;
    }
    else
    {
        IsRotated = true;
    }
}



