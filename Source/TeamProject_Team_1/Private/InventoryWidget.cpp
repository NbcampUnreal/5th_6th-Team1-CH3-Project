// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryWidget.h"
#include "Blueprint/DragDropOperation.h"
#include "PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "FPSItemBase.h"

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

		FVector Start = CharacterRef->GetActorLocation() + CharacterRef->GetActorForwardVector() * 700.f; //캐릭터 앞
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
			UE_LOG(LogTemp, Log, TEXT("Hit ground at: %s"), *HitResult.Location.ToString());
		}
		else
		{
			SpawnLocation = Start; // 바닥이 없으면 그냥 앞에 스폰
			UE_LOG(LogTemp, Warning, TEXT("No ground detected, spawning in air at: %s"), *SpawnLocation.ToString());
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
