#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"

class UCanvasPanel;
class UBorder;
class UBackgroundBlur;
class UTextBlock;
class UProgressBar;
class UVerticalBox;
class UButton;
class APlayerCharacter;
class AFPSItemBase;

UCLASS()
class TEAMPROJECT_TEAM_1_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* Canvas;

	UPROPERTY(meta = (BindWidget))
	UBorder* BackgroundBorder;

	UPROPERTY(meta = (BindWidget))
	UBackgroundBlur* Blur;

	AFPSItemBase* SpawnedItem;
	AFPSItemBase* SelectedItem;

	UFUNCTION()
	void HandleItemClicked(AFPSItemBase* ClickedItem);

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* Vertical_ItemData;

	void UpdateWeightUI();

protected:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_ItemID;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_ItemDescription;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_Price;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_ItemWeight;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_CurrentWeight;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* ProgressBar_Weight;

	UPROPERTY(meta = (BindWidget))
	UButton* Button_Sell;

	UPROPERTY(meta = (BindWidget))
	UButton* Button_Use;

	UPROPERTY(meta = (BindWidget))
	UButton* Button_Drop;

	APlayerCharacter* CharacterRef;

	virtual void NativeConstruct() override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation);

	UFUNCTION()
	void OnDropButtonClicked();

	UFUNCTION()
	void OnUseButtonClicked();

	UFUNCTION()
	void OnSellButtonClicked();
};
