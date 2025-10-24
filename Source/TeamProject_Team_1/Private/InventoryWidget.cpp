#include "InventoryWidget.h"
#include "PlayerCharacter.h"
#include "FPSItemBase.h"
#include "Blueprint/DragDropOperation.h"
#include "Kismet/GameplayStatics.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CharacterRef = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
}

FReply UInventoryWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

bool UInventoryWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (InOperation->Payload)
	{
		FVector SpawnLocation;
		FRotator SpawnRotation = CharacterRef->GetActorRotation();

		UWorld* World = CharacterRef ? CharacterRef->GetWorld() : GetWorld();
		if (!World) return false;

		FVector Start = CharacterRef->GetActorLocation() + CharacterRef->GetActorForwardVector() * 250.f; //캐릭터 앞
		FVector End = Start - FVector(0.f, 0.f, 500.f);

		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(CharacterRef);

		bool bHit = World->LineTraceSingleByChannel(
			HitResult,
			Start,
			End,
			ECC_Visibility,
			Params
		);

		if (bHit)
		{
			SpawnLocation = HitResult.Location + FVector(0.f, 0.f, 10.f);
		}
		else
		{
			SpawnLocation = Start; // 바닥이 없으면 그냥 앞에 스폰
		}

		const float SearchRadius = 50.f;     // 검사 반경 (아이템 크기에 따라 조정)
		const int32 MaxAttempts = 10;        // 시도 횟수 제한
		int32 Attempt = 0;

		bool bFoundSpot = false;

		for (int32 i = 0; i < MaxAttempts; i++)
		{
			bool bOverlapping = World->OverlapBlockingTestByChannel(
				SpawnLocation,
				FQuat::Identity,
				ECC_WorldDynamic,
				FCollisionShape::MakeSphere(SearchRadius),
				Params
			);

			if (!bOverlapping)
			{
				bFoundSpot = true;
				break;
			}

			// 랜덤한 방향으로 조금 이동
			float Angle = FMath::RandRange(0.f, 2 * PI);
			FVector Offset(FMath::Cos(Angle), FMath::Sin(Angle), 0.f);
			SpawnLocation += Offset * (SearchRadius * 2.f + 10.f);
		}

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		
		SpawnedItem = World->SpawnActor<AFPSItemBase>(InOperation->Payload->GetClass(), SpawnLocation, SpawnRotation, SpawnParams);

		if (SpawnedItem)
		{
			UE_LOG(LogTemp, Log, TEXT("Spawned %s at %s"), *SpawnedItem->GetName(), *SpawnLocation.ToString());
			return true;
		}

		return true;
	}
	else
	{
		return false;
	}
}
