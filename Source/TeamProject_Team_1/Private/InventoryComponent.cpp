#include "InventoryComponent.h"
#include "FPSItemBase.h"
#include "InventoryGridWidget.h"
#include "InventoryWidget.h"
#include "StatusIconType.h"
#include "FPSHUD.h"
#include "FPSPlayerController.h"
#include "FPSGameInstance.h"
#include "InventorySaveItem.h"
#include "Kismet/GameplayStatics.h"


UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
}


void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (AddedItem)
	{
		InventoryGridWidgetRef->Refresh();
		AddedItem = false;
	}

}

//아이템을 인벤토리에 넣을 수 있는지 확인 후 가능하면 배치
bool UInventoryComponent::TryAddItem(AFPSItemBase* ItemToAdd)
{
	if (ItemToAdd)
	{
		for (int32 i = 0; i < Items.Num(); ++i)
		{
			if (IsRoomAvailable(ItemToAdd, i))
			{
				int32 SafeIndex = i;
				FIntPoint Tile = IndexToTile(SafeIndex);

				Tile.X = FMath::Clamp(Tile.X, 0, Colums - ItemToAdd->GetDimensions().X);
				Tile.Y = FMath::Clamp(Tile.Y, 0, Rows - ItemToAdd->GetDimensions().Y);
				SafeIndex = TileToIndex(Tile);
				if (SafeIndex == INDEX_NONE) continue;
				
				AddItemAt(ItemToAdd, SafeIndex);
				IncreaseWeight(ItemToAdd->ItemData.Weight);
				return true;
			}
		}
		ItemToAdd->RotateItem();
		for (int32 i = 0; i < Items.Num(); ++i)
		{
			if (IsRoomAvailable(ItemToAdd, i))
			{
				int32 SafeIndex = i;
				FIntPoint Tile = IndexToTile(SafeIndex);

				Tile.X = FMath::Clamp(Tile.X, 0, Colums - ItemToAdd->GetDimensions().X);
				Tile.Y = FMath::Clamp(Tile.Y, 0, Rows - ItemToAdd->GetDimensions().Y);
				SafeIndex = TileToIndex(Tile);
				if (SafeIndex == INDEX_NONE) continue;
				
				AddItemAt(ItemToAdd, SafeIndex);
				IncreaseWeight(ItemToAdd->ItemData.Weight);
				return true;
			}
		}
		ItemToAdd->RotateItem();
		return false;
	}
	return false;
}

//아이템이 들어갈 공간이 있는지 확인
bool UInventoryComponent::IsRoomAvailable(AFPSItemBase* ItemToAdd, int32 TopLeftIndex)
{
	if (!ItemToAdd || TopLeftIndex == INDEX_NONE) return false;
	
	FIntPoint Dimensions = ItemToAdd->GetDimensions();
	FIntPoint Tile = IndexToTile(TopLeftIndex);

	Tile.X = FMath::Clamp(Tile.X, 0, Colums - Dimensions.X);
	Tile.Y = FMath::Clamp(Tile.Y, 0, Rows - Dimensions.Y);

	for (int32 i = Tile.X; i <= Tile.X + Dimensions.X - 1; ++i)
	{
		for (int32 j = Tile.Y; j <= Tile.Y + Dimensions.Y - 1; ++j)
		{
			FIntPoint CurrentTile(i, j);

			if (!IsTileValid(CurrentTile))
			{
				UE_LOG(LogTemp, Warning, TEXT("IsRoomAvailable: Invalid tile (%d,%d)"), i, j);
				return false;
			}

			int32 Index = TileToIndex(CurrentTile);
			if (Index == INDEX_NONE || !GetResultAtIndex(Index))
			{
				UE_LOG(LogTemp, Warning, TEXT("IsRoomAvailable: Index invalid for tile (%d,%d)"), i, j);
				return false;
			}

			if (GetItemAtIndex(Index))
			{
				return false;
			}
		}
	}
	return true;
}

//타일 좌표가 인벤토리 범위 안에 있는지 확인
bool UInventoryComponent::IsTileValid(FIntPoint Tile)
{
	if (Tile.X >= 0 && Tile.Y >= 0 && Tile.X < Colums && Tile.Y < Rows)
	{
		return true;
	}
	else
	{
		return false;
	}
}

//아이템이 인벤토리 배열 내부에 들어갈 수 있는지
bool UInventoryComponent::GetResultAtIndex(int32 Index)
{
	if (Index == INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("GetResultAtIndex: Index is INDEX_NONE"));
		return false;
	}

	if (Items.IsValidIndex(Index))
	{
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("GetResultAtIndex: Invalid index %d"), Index);
	return false;
}

//인덱스에 있는 아이템 반환
AFPSItemBase* UInventoryComponent::GetItemAtIndex(int32 Index)
{
	if (Index == INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("GetItemAtIndex: Index is INDEX_NONE"));
		return nullptr;
	}

	if (Items.IsValidIndex(Index))
	{
		return Items[Index];
	}

	UE_LOG(LogTemp, Warning, TEXT("GetItemAtIndex: Invalid index %d"), Index);
	return nullptr;
}

//index를 타일 좌표로
FIntPoint UInventoryComponent::IndexToTile(int32 Index)
{
	return FIntPoint(Index % Colums, Index / Colums);
}

//타일 좌표를 index로
int32 UInventoryComponent::TileToIndex(FIntPoint Tile)
{
	int32 Index = Tile.X + Tile.Y * Colums;

	if (Tile.X < 0 || Tile.Y < 0 || Tile.X >= Colums || Tile.Y >= Rows)
	{
		UE_LOG(LogTemp, Warning, TEXT("TileToIndex: invalid tile (%d, %d)"), Tile.X, Tile.Y);
		return INDEX_NONE;
	}

	return Index;
}

//인벤토리 items 배열에 아이템 배치
//아이템이 차지하는 모든 칸을 같은 아이템으로 채움
void UInventoryComponent::AddItemAt(AFPSItemBase* ItemToAdd, int32 TopLeftIndex)
{
	if (!ItemToAdd || TopLeftIndex == INDEX_NONE) return;
	
	FIntPoint Dimensions = ItemToAdd->GetDimensions();
	FIntPoint Tile = IndexToTile(TopLeftIndex);

	for (int32 i = Tile.X; i <= Tile.X + Dimensions.X - 1; ++i)
	{
		for (int32 j = Tile.Y; j <= Tile.Y + Dimensions.Y - 1; ++j)
		{
			//Items[TileToIndex(FIntPoint(i, j))] = ItemToAdd;
			FIntPoint TargetTile(i, j);

			if (!IsTileValid(TargetTile))
			{
				UE_LOG(LogTemp, Warning, TEXT("AddItemAt: Skipping invalid tile (%d,%d)"), i, j);
				continue;
			}

			int32 Index = TileToIndex(TargetTile);
			if (Index == INDEX_NONE || !Items.IsValidIndex(Index)) continue;

			if (Items[Index] && Items[Index] != ItemToAdd)
			{
				UE_LOG(LogTemp, Warning, TEXT("AddItemAt: Tile (%d,%d) already occupied by %s"), i, j, *Items[Index]->GetName());
				continue;
			}

			Items[Index] = ItemToAdd;
		}
	}

	AddedItem = true;
}

TMap<AFPSItemBase*, FIntPoint> UInventoryComponent::GetAllItems()
{
	for (int32 i = 0; i < Items.Num(); ++i)
	{
		if (Items[i])
		{
			if (!AllItems.Contains(Items[i]))
			{
				AllItems.Add(Items[i], IndexToTile(i));
			}
		}
	}

	return AllItems;
}

void UInventoryComponent::SetInventoryGridWidget(UInventoryGridWidget* GridWidget)
{
	InventoryGridWidgetRef = GridWidget;
}

void UInventoryComponent::SetInventoryWidget(UInventoryWidget* InventoryWidget)
{
	InventoryWidgetRef = InventoryWidget;
}

void UInventoryComponent::IncreaseWeight(float ItemWeight)
{
	CurrentWeight += ItemWeight;

	if (InventoryWidgetRef)
	{
		InventoryWidgetRef->UpdateWeightUI();
	}

	APlayerController* GetPlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (GetPlayerController)
	{
		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(GetPlayerController);

		APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(PlayerController->GetPawn());

		if (PlayerCharacter)
		{
			PlayerCharacter->UpdateMovementSpeed();
		}

		if (CurrentWeight > MaxWeight)
		{
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::OverWeight, true);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedDown, true);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::Tired, true);
		}
		else if (CurrentWeight > MaxWeight * 0.8f)
		{
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::OverWeight, false);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedDown, true);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::Tired, false);
		}
		else
		{
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::OverWeight, false);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedDown, false);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::Tired, false);
		}
	}
}

void UInventoryComponent::DecreaseWeight(float ItemWeight)
{
	CurrentWeight = FMath::Max(0.f, CurrentWeight - ItemWeight);

	if (InventoryWidgetRef)
	{
		InventoryWidgetRef->UpdateWeightUI();
	}

	APlayerController* GetPlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (GetPlayerController)
	{
		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(GetPlayerController);

		APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(PlayerController->GetPawn());

		if (PlayerCharacter)
		{
			PlayerCharacter->UpdateMovementSpeed();
		}

		if (CurrentWeight > MaxWeight)
		{
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::OverWeight, true);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedDown, true);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::Tired, true);
		}
		else if (CurrentWeight > MaxWeight * 0.8f)
		{
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::OverWeight, false);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedDown, true);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::Tired, false);
		}
		else
		{
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::OverWeight, false);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedDown, false);
			PlayerController->HUDWidgetRef->SetIconVisibility(EStatusIconType::Tired, false);
		}
	}
}

void UInventoryComponent::RemoveItem(AFPSItemBase* ItemToRemove)
{
	if (ItemToRemove)
	{
		for (int32 i = 0; i < Items.Num(); ++i)
		{
			if (Items[i] == ItemToRemove)
			{
				Items[i] = nullptr;
			}
		}

		DecreaseWeight(ItemToRemove->ItemData.Weight);
	}
}

void UInventoryComponent::RefreshAllItems()
{
	AllItems.Empty();

	for (int32 i = 0; i < Items.Num(); ++i)
	{
		if (Items[i])
		{
			AllItems.Add(Items[i], IndexToTile(i));
		}
	}
}

void UInventoryComponent::SaveInventory()
{
	UFPSGameInstance* GI = UFPSGameInstance::Get(GetWorld());
	if (!GI) return;

	GI->SavedInventory.Empty();

	for (auto& Pair : GetAllItems())
	{
		AFPSItemBase* Item = Pair.Key;
		FIntPoint Position = Pair.Value;

		if (Item)
		{
			UInventorySaveItem* StoredItem = NewObject<UInventorySaveItem>(GI);
			StoredItem->ItemClass = Item->GetClass();
			StoredItem->ItemData = Item->ItemData;
			StoredItem->Position = Position;
			StoredItem->bIsRotated = Item->GetIsRotated();

			GI->SavedInventory.Add(StoredItem);
		}
	}

	GI->SavedWeight = CurrentWeight;
}

void UInventoryComponent::LoadInventory()
{
	UFPSGameInstance* GI = UFPSGameInstance::Get(GetWorld());
	if (!GI) return;

	Items.Init(nullptr, Colums * Rows);
	AllItems.Empty();
	CurrentWeight = 0.f;

	if (GI->SavedInventory.Num() == 0)
	{
		if (InventoryWidgetRef)
		{
			InventoryWidgetRef->UpdateWeightUI();
		}

		if (InventoryGridWidgetRef)
		{
			InventoryGridWidgetRef->Refresh();
		}

		return;
	}

	for (const UInventorySaveItem* SavedItem : GI->SavedInventory)
	{
		if (!SavedItem) continue;
		
		AFPSItemBase* NewItem = NewObject<AFPSItemBase>(GetOwner(), SavedItem->ItemClass);

		if (NewItem)
		{
			NewItem->ItemData = SavedItem->ItemData;
			if (SavedItem->bIsRotated) NewItem->RotateItem();

			int32 TopLeftIndex = TileToIndex(SavedItem->Position);
			AddItemAt(NewItem, TopLeftIndex);
		}
	}

	RefreshAllItems();

	CurrentWeight = GI->SavedWeight;

	if (InventoryWidgetRef)
		InventoryWidgetRef->UpdateWeightUI();

	if (InventoryGridWidgetRef) 
		InventoryGridWidgetRef->Refresh();
}
