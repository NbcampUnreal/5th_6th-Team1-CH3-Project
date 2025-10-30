// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemWidget.h"
#include "PlayerCharacter.h"
#include "FPSItemBase.h"
#include "InventoryComponent.h"
#include "InventoryGridWidget.h"
#include "InventoryWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/CanvasPanelSlot.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Border.h"
#include "Blueprint/DragDropOperation.h"


void UItemWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CharacterRef = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	if (CharacterRef->InventoryComponent->InventoryGridWidgetRef->Dropped)
	{
		Refresh(CharacterRef->InventoryComponent->InventoryGridWidgetRef->DroppedItem);
	}
	else if (CharacterRef)
	{
		Refresh(CharacterRef->ItemToAdd);
	}
}

void UItemWidget::Refresh(AActor* ItemToAdd)
{
	Item = Cast<AFPSItemBase>(ItemToAdd);
	if (!Item || !ItemImage) return;

	ItemImage->SetBrushFromTexture(Item->ItemData.Icon);

	float Angle = Item->GetIsRotated() ? 90.f : 0.f;
	ItemImage->SetRenderTransformAngle(Angle);

	Size = FVector2D(
		Item->GetDimensions().X * CharacterRef->InventoryComponent->TileSize,
		Item->GetDimensions().Y * CharacterRef->InventoryComponent->TileSize
	);

	BackgroundSizeBox->SetWidthOverride(Size.X);
	BackgroundSizeBox->SetHeightOverride(Size.Y);

	if (UCanvasPanelSlot* ImageAsCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(ItemImage))
	{
		ImageAsCanvasSlot->SetSize(Size);
	}
}

void UItemWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	if (bIsSelected)
	{
		BackgroundBorder->SetBrushColor(FLinearColor(1.f, 1.f, 0.f, 0.5f));
	}
	else
	{
		BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.2f));
	}
}

void UItemWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	if (bIsSelected)
	{
		BackgroundBorder->SetBrushColor(FLinearColor(1.f, 1.f, 0.f, 0.5f));
	}
	else
	{
		BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.5f));
	}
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
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		if (Item && OnItemClicked.IsBound())
		{
			OnItemClicked.Broadcast(Item);
		}
		return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}
	return FReply::Unhandled();
}

void UItemWidget::SetSelected(bool bSelected)
{
	bIsSelected = bSelected;

	if (BackgroundBorder)
	{
		if (bIsSelected)
		{
			BackgroundBorder->SetBrushColor(FLinearColor(1.f, 1.f, 0.f, 0.5f));
		}
		else
		{
			BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.5f));
		}
	}
}
