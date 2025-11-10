#include "InventoryGridWidget.h"
#include "InventoryComponent.h"
#include "InventoryWidget.h"
#include "ItemWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "PlayerCharacter.h"
#include "FPSItemBase.h"
#include "FPSPlayerController.h"

//inventory UI resize
void UInventoryGridWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	CharacterRef = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	if (!CharacterRef) return;

	InventoryComponent = CharacterRef->InventoryComponent;
	if (!InventoryComponent) return;

	SetIsFocusable(true);

	Colums = InventoryComponent->Colums;
	Rows = InventoryComponent->Rows;
	TileSize = InventoryComponent->TileSize;

	float NewWidth = Colums * TileSize;
	float NewHeight = Rows * TileSize;

	if (LineStructData)
	{
		delete LineStructData;
		LineStructData = nullptr;
	}

	LineStructData = new FLines();

	StartX = {};
	StartY = {};
	EndX = {};
	EndY = {};

	UCanvasPanelSlot* BorderAsCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(GridBorder);
	BorderAsCanvasSlot->SetSize(FVector2D(NewWidth, NewHeight));

	CreateLineSegments();

	InventoryComponent->SetInventoryGridWidget(this);
	
}

//Draw inventory lines
void UInventoryGridWidget::CreateLineSegments()
{
	if (!LineStructData) return;

	LineStructData->XLines.Empty();
	LineStructData->YLines.Empty();
	
	for (int32 i = 0; i <= Colums; ++i)
	{
		float X = i * TileSize;

		LineStructData->XLines.Add(FVector2D(X, X));
		LineStructData->YLines.Add(FVector2D(0.f, Rows * TileSize));
	}

	for (int32 i = 0; i <= Rows; ++i)
	{
		float Y = i * TileSize;

		LineStructData->YLines.Add(FVector2D(Y, Y));
		LineStructData->XLines.Add(FVector2D(0.f, Colums * TileSize));
	}

	for (const FVector2D Elements : LineStructData->XLines)
	{
		StartX.Add(Elements.X);
		EndX.Add(Elements.Y);
	}

	for (const FVector2D Elements : LineStructData->YLines)
	{
		StartY.Add(Elements.X);
		EndY.Add(Elements.Y);
	}
}

int32 UInventoryGridWidget::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	int32 CurrentLayer = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);

	FPaintContext PaintContext(AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
	FLinearColor CustomColor(0.5f, 0.5f, 0.5f, 0.5f);
	FVector2D TopLeft = GridBorder->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0.f, 0.f));

	// 救傈己 眉农
	if (!LineStructData)
	{
		return CurrentLayer;
	}

	if (!GridBorder)
	{
		return CurrentLayer;
	}

	int32 k = 0;
	for (int32 i = 0; i < LineStructData->XLines.Num(); ++i)
	{
		for (int32 j = 0; j < LineStructData->YLines.Num(); ++j)
		{
			k = i;
		}

		UWidgetBlueprintLibrary::DrawLine(PaintContext, FVector2D(StartX[i], StartY[k]) + TopLeft, FVector2D(EndX[i], EndY[k]) + TopLeft, CustomColor);
	}

	if (DrawDropLocation)
	{
		AFPSItemBase* Item = Cast<AFPSItemBase>(DraggedPayload);

		if (IsRoomAvailableForPayload(Item))
		{
			DrawBackgroundBox(Item, FLinearColor(0.f, 1.f, 0.f, 0.25f), AllottedGeometry, TopLeft, OutDrawElements, LayerId);
		}
		else
		{
			DrawBackgroundBox(Item, FLinearColor(1.f, 0.f, 0.f, 0.25f), AllottedGeometry, TopLeft, OutDrawElements, LayerId);
		}
	}

	return int32();
}

bool UInventoryGridWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (InOperation->Payload)
	{
		DroppedItem = Cast<AFPSItemBase>(InOperation->Payload);

		if (IsRoomAvailableForPayload(DroppedItem))
		{
			InventoryComponent->RefreshAllItems();
			InventoryComponent->AddItemAt(DroppedItem, InventoryComponent->TileToIndex(DraggedItemTopLeftTile));
			InventoryComponent->IncreaseWeight(DroppedItem->ItemData.Weight);
		}
		else
		{
			InventoryComponent->RefreshAllItems();
			if (!InventoryComponent->TryAddItem(DroppedItem))
			{
				if (InOperation->Payload)
				{
					FRotator SpawnRotation = CharacterRef->GetActorRotation();

					UWorld* World = CharacterRef ? CharacterRef->GetWorld() : GetWorld();
					if (!World) return false;

					AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(CharacterRef->GetController());
					if (!PlayerController) return false;

					FRotator HorizontalRotation(0.f, PlayerController->GetControlRotation().Yaw, 0.f);
					
					FVector Forward = CharacterRef->GetActorForwardVector();
					FVector StartLocation = CharacterRef->GetActorLocation() + Forward * 300.f;
					FVector SpawnLocation = StartLocation;

					FVector End = StartLocation - FVector(0.f, 0.f, 500.f);

					FHitResult HitResult;
					FCollisionQueryParams Params;
					Params.AddIgnoredActor(CharacterRef);

					bool bHit = World->LineTraceSingleByChannel(
						HitResult,
						StartLocation,
						End,
						ECC_Visibility,
						Params
					);

					if (bHit)
					{
						SpawnLocation = HitResult.Location + FVector(0.f, 0.f, 5.f);
					}

					float RandomAngle = FMath::RandRange(0.f, 2 * PI);
					float RandomDistance = FMath::RandRange(0.f, 100.f);
					FVector Offset(FMath::Cos(RandomAngle) * RandomDistance, FMath::Sin(RandomAngle) * RandomDistance, 0.f);
					FVector RotatedOffset = HorizontalRotation.RotateVector(Offset);
					SpawnLocation += RotatedOffset;

					FActorSpawnParameters SpawnParams;
					SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

					AFPSItemBase* SpawnedItem = World->SpawnActor<AFPSItemBase>(InOperation->Payload->GetClass(), SpawnLocation, SpawnRotation, SpawnParams);
				}
			}
		}

		Dropped = true;
		DrawDropLocation = false;
		return true;
	}
	return false;
}

bool UInventoryGridWidget::IsRoomAvailableForPayload(AFPSItemBase* Item) const
{
	if (Item)
	{
		return InventoryComponent->IsRoomAvailable(Item, InventoryComponent->TileToIndex(DraggedItemTopLeftTile));
	}
	return false;
}

bool UInventoryGridWidget::NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (InOperation->Payload)
	{
		DraggedItem = Cast<AFPSItemBase>(InOperation->Payload);

		if (!DraggedItem) return false;

		FVector2D ScreenPosition = InDragDropEvent.GetScreenSpacePosition();
		FVector2D LocalPosition = InGeometry.AbsoluteToLocal (ScreenPosition);

		FVector2D GridStarterCoordinates = GridBorder->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0.f, 0.f));
		FVector2D AdjustedPosition = LocalPosition - GridStarterCoordinates;

		FIntPoint ResultTile;

		bool Down_ = MousePostionInTileResult(AdjustedPosition).Down;
		bool Right_ = MousePostionInTileResult(AdjustedPosition).Right;

		if (Right_)
		{
			ResultTile.X = FMath::Clamp(DraggedItem->GetDimensions().X - 1, 0, DraggedItem->GetDimensions().X - 1);
		}
		else
		{
			ResultTile.X = FMath::Clamp(DraggedItem->GetDimensions().X, 0, DraggedItem->GetDimensions().X);
		}

		if (Down_)
		{
			ResultTile.Y = FMath::Clamp(DraggedItem->GetDimensions().Y - 1, 0, DraggedItem->GetDimensions().Y - 1);
		}
		else
		{
			ResultTile.Y = FMath::Clamp(DraggedItem->GetDimensions().Y, 0, DraggedItem->GetDimensions().Y);
		}

		DraggedItemTopLeftTile = FIntPoint(FMath::TruncToInt32(AdjustedPosition.X / InventoryComponent->TileSize),
			FMath::TruncToInt32(AdjustedPosition.Y / InventoryComponent->TileSize)) - (ResultTile / 2);

		DraggedItemTopLeftTile.X = FMath::Clamp(DraggedItemTopLeftTile.X, 0, InventoryComponent->Colums - DraggedItem->GetDimensions().X);
		DraggedItemTopLeftTile.Y = FMath::Clamp(DraggedItemTopLeftTile.Y, 0, InventoryComponent->Rows - DraggedItem->GetDimensions().Y);

		return true;
	}
	return false;
}

FMousePositionInTile UInventoryGridWidget::MousePostionInTileResult(FVector2D MousePostion)
{
	MousePostionInTile.Right = fmod(MousePostion.X, InventoryComponent->TileSize) > (InventoryComponent->TileSize / 2);
	MousePostionInTile.Down = fmod(MousePostion.Y, InventoryComponent->TileSize) > (InventoryComponent->TileSize / 2);
	
	return MousePostionInTile;
}

FReply UInventoryGridWidget::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::R)
	{
		if (DraggedItem)
		{
			DraggedItem->RotateItem();

			if (StoredDragOperation)
			{
				UItemWidget* VisualDraggedItem = Cast<UItemWidget>(StoredDragOperation->DefaultDragVisual);

				if (VisualDraggedItem)
				{
					VisualDraggedItem->Refresh(DraggedItem);
				}
				return FReply::Handled();
			}
		}
	}

	// 困连 见扁扁
	if (InKeyEvent.GetKey() == EKeys::Tab)
	{
		if (CharacterRef)
		{
			CharacterRef->ToggleInventory(); 
		}
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

void UInventoryGridWidget::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	DraggedPayload = InOperation->Payload;

	DrawDropLocation = true;

	UDragDropOperation* DragOperation = Cast<UDragDropOperation>(InOperation);
	if (DragOperation)
	{
		StoredDragOperation = DragOperation;
	}
}

void UInventoryGridWidget::NativeOnDragLeave(const FDragDropEvent& InMouseEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InMouseEvent, InOperation);

	DraggedPayload = nullptr;

	DrawDropLocation = false;
}

void UInventoryGridWidget::DrawBackgroundBox(AFPSItemBase* Item, FLinearColor MyTintColor, const FGeometry& AllottedGeometry, FVector2D TopLeftCorner, FSlateWindowElementList& OutDrawElements, int32 LayedId) const
{
	FSlateBrush BoxBrush;
	BoxBrush.DrawAs = ESlateBrushDrawType::Box;

	FVector2D BoxSize(Item->GetDimensions().X * InventoryComponent->TileSize, Item->GetDimensions().Y * InventoryComponent->TileSize);
	FIntPoint BoxPosition(DraggedItemTopLeftTile.X * InventoryComponent->TileSize, DraggedItemTopLeftTile.Y * InventoryComponent->TileSize);

	FPaintGeometry PaintGeometry = AllottedGeometry.ToPaintGeometry(BoxSize, FSlateLayoutTransform(TopLeftCorner + BoxPosition));

	FSlateDrawElement::MakeBox(OutDrawElements, LayedId, PaintGeometry, &BoxBrush, ESlateDrawEffect::None, MyTintColor);
}

void UInventoryGridWidget::Refresh()
{
	if (!InventoryComponent) return;
	
	TArray<AFPSItemBase*> Keys;
	InventoryComponent->GetAllItems().GetKeys(Keys);
	
	if (CharacterRef->ItemWidgetClass)
	{
		CharacterRef->ItemWidget = CreateWidget<UItemWidget>(GetWorld(), CharacterRef->ItemWidgetClass);

		for (AFPSItemBase* AddedItem: Keys)
		{
			CharacterRef->ItemWidget->SetOwningPlayer(GetOwningPlayer());

			UInventoryWidget* IWTarget = Cast<UInventoryWidget>(CharacterRef->InventoryWidget);
			if (IWTarget)
			{
				CharacterRef->ItemWidget->OnItemClicked.RemoveDynamic(IWTarget, &UInventoryWidget::HandleItemClicked);
				CharacterRef->ItemWidget->OnItemClicked.AddDynamic(IWTarget, &UInventoryWidget::HandleItemClicked);
			}

			if (!AddedItem) continue;

			int32 X = InventoryComponent->GetAllItems()[AddedItem].X * InventoryComponent->TileSize;
			int32 Y = InventoryComponent->GetAllItems()[AddedItem].Y * InventoryComponent->TileSize;

			PanelSlot = GridCanvas->AddChild(CharacterRef->ItemWidget);
			Cast<UCanvasPanelSlot>(PanelSlot)->SetAutoSize(true);
			Cast<UCanvasPanelSlot>(PanelSlot)->SetPosition(FVector2D(X, Y));
		}
	}
}