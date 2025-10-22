#include "InventoryGridWidget.h"
#include "InventoryComponent.h"
#include "ItemWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "PlayerCharacter.h"

//inventory UI resize
void UInventoryGridWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	CharacterRef = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	if (!CharacterRef) return;

	InventoryComponent = CharacterRef->InventoryComponent;
	if (!InventoryComponent) return;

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

	// 안전성 체크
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

	return int32();
}

void UInventoryGridWidget::Refresh()
{
	TArray<AFPSItemBase*> Keys;
	InventoryComponent->GetAllItems().GetKeys(Keys);
	
	if (CharacterRef->ItemWidgetClass)
	{
		CharacterRef->ItemWidget = CreateWidget(GetWorld(), CharacterRef->ItemWidgetClass);

		for (AFPSItemBase* AddedItem: Keys)
		{
			CharacterRef->ItemWidget->SetOwningPlayer(GetOwningPlayer());

			int32 X = InventoryComponent->GetAllItems()[AddedItem].X * InventoryComponent->TileSize;
			int32 Y = InventoryComponent->GetAllItems()[AddedItem].Y * InventoryComponent->TileSize;

			PanelSlot = GridCanvas->AddChild(CharacterRef->ItemWidget);
			Cast<UCanvasPanelSlot>(PanelSlot)->SetAutoSize(true);
			Cast<UCanvasPanelSlot>(PanelSlot)->SetPosition(FVector2D(X, Y));
		}
	}
	
}