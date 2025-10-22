#pragma once

#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "InventoryComponent.h"
#include "InventoryDataStruct.h"
#include "PlayerCharacter.h"
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryGridWidget.generated.h"

class UCanvasPanel;
class UBorder;

UCLASS()
class TEAMPROJECT_TEAM_1_API UInventoryGridWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	//UI
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* Canvas;

	UPROPERTY(meta = (BindWidget))
	UBorder* GridBorder;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* GridCanvas;

	//아이템 아이콘
	APlayerCharacter* CharacterRef;
	UInventoryComponent* InventoryComponent;

	UPanelSlot* PanelSlot;

	//inventory size
	int32 Colums;
	int32 Rows;
	float TileSize;

	TArray<float> StartX;
	TArray<float> StartY;
	TArray<float> EndX;
	TArray<float> EndY;

	FLines* LineStructData;

	//Function
	virtual void NativeConstruct() override;
	void CreateLineSegments();

	virtual int32 NativePaint(
		const FPaintArgs& Args,
		const FGeometry& AllottedGeometry,
		const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements,
		int32 LayerId,
		const FWidgetStyle& InWidgetStyle,
		bool bParentEnabled) const override;

	//인벤토리에 아이템 추가
	void Refresh();
};
