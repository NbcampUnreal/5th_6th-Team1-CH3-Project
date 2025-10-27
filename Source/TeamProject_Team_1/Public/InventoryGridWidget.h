#pragma once

#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "InventoryDataStruct.h"
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryGridWidget.generated.h"

class UCanvasPanel;
class UBorder;
class UInventoryComponent;
class APlayerCharacter;
class AFPSItemBase;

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

protected:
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

	//아이템 드래그 후 드랍 했을 때 실행
	bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	//아이템 드랍시 충분한 공간이 있는지 확인
	bool IsRoomAvailableForPayload(AFPSItemBase* Item) const;

	//아이템 위치 계산
	bool NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	FMousePositionInTile MousePostionInTileResult(FVector2D MousePostion);

	FMousePositionInTile MousePostionInTile;
	FIntPoint DraggedItemTopLeftTile;

	//아이템 회전
	FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	UDragDropOperation* StoredDragOperation;

	AFPSItemBase* DraggedItem;
	
	//아이템이 들어갈 수 있는지를 시각화
	bool DrawDropLocation;

	void NativeOnDragLeave(const FDragDropEvent& InMouseEvent, UDragDropOperation* InOperation) override;

	void DrawBackgroundBox(
		AFPSItemBase* Item, 
		FLinearColor MyTintColor, 
		const FGeometry& AllottedGeometry, 
		FVector2D TopLeftCorner, 
		FSlateWindowElementList& OutDrawElements, 
		int32 LayedId) const;

	UObject* DraggedPayload;

public:
	//인벤토리에 아이템 추가
	void Refresh();

	AFPSItemBase* DroppedItem;

	bool Dropped = false;
};
