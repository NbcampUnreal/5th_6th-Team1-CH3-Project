// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemWidget.h"
#include "PlayerCharacter.h"
#include "FPSItemBase.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Image.h"
#include "InventoryComponent.h"
#include "Components/SizeBox.h"
#include "Components/CanvasPanelSlot.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Border.h"
#include "Blueprint/DragDropOperation.h"


void UItemWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CharacterRef = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	if (CharacterRef)
	{
		Refresh(CharacterRef->ItemToAdd);
	}
}

void UItemWidget::Refresh(AActor* ItemToAdd)
{
	Item = Cast<AFPSItemBase>(ItemToAdd);

	ItemImage->SetBrushFromTexture(Item->ItemData.Icon);

	Size = FVector2D(Item->ItemData.Dimensions.X * CharacterRef->InventoryComponent->TileSize, Item->ItemData.Dimensions.Y * CharacterRef->InventoryComponent->TileSize);

	BackgroundSizeBox->SetWidthOverride(Size.X);
	BackgroundSizeBox->SetHeightOverride(Size.Y);

	UCanvasPanelSlot* ImageAsCancasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(ItemImage);
	ImageAsCancasSlot->SetSize(Size);
}

void UItemWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.2f));
}

void UItemWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.5f));
}

void UItemWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.5f));

	UDragDropOperation* DragOperation = NewObject<UDragDropOperation>();
	DragOperation->DefaultDragVisual = this;

	DragOperation->Payload = Item;

	CharacterRef->InventoryComponent->RemoveItem(Item);

	OutOperation = DragOperation;

	this->RemoveFromParent();
}

FReply UItemWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
}
