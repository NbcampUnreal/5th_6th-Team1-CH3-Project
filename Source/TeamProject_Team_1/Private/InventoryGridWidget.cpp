#include "InventoryGridWidget.h"
#include "InventoryComponent.h"
#include "ItemWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
//캐릭터 헤더 추가

//inventory UI resize
void UInventoryGridWidget::NativeConstruct()
{
	Super::NativeConstruct();
	/*
	ACharacter* Player = Cast<ACharacter>(GetOwningPlayerPawn());

	UInventoryComponent* InventoryComponent = Player->InventoryComponent;

	if (!Player) return;

	Colums = InventoryComponent->Colums;
	Rows = InventoryComponent->Rows;
	TileSize = InventoryComponent->TileSize;

	float NewWidth = Colums * TileSize;
	float NewHeight = Rows * TileSize;

	LineStructData = new FLines();

	StartX = {};
	StartY = {};
	EndX = {};
	EndY = {};

	UCanvasPanelSlot* BorderAsCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(GridBorder);
	BorderAsCanvasSlot->SetSize(FVector2D(NewWidth, NewHeight));

	CreateLineSegments();
	*/
}

//Draw inventory lines
void UInventoryGridWidget::CreateLineSegments()
{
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
	Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);

	FPaintContext PaintContext(AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
	FLinearColor CustomColor(0.5f, 0.5f, 0.5f, 0.5f);
	FVector2D TopLeft = GridBorder->GetCachedGeometry().GetAbsolutePosition();

	for (int32 i = 0; i <= Colums; ++i)
	{
		float X = i * TileSize;
		UWidgetBlueprintLibrary::DrawLine(PaintContext, TopLeft + FVector2D(X, 0), TopLeft + FVector2D(X, Rows * TileSize), CustomColor);
	}

	for (int32 j = 0; j <= Rows; ++j)
	{
		float Y = j * TileSize;
		UWidgetBlueprintLibrary::DrawLine(PaintContext, TopLeft + FVector2D(0, Y), TopLeft + FVector2D(Colums * TileSize, Y), CustomColor);
	}

	return LayerId + 1;
}

void UInventoryGridWidget::Refresh()
{
	TArray<AFPSItemBase*> Keys;

	InventoryComponent->GetAllItems().GetKeys(Keys);
	
	/*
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
	*/


	
}