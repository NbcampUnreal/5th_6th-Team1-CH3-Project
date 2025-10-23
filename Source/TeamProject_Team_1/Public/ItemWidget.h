#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemWidget.generated.h"

class UCanvasPanel;
class USizeBox;
class UBorder;
class UImage;
class APlayerCharacter;
class AFPSItemBase;

UCLASS()
class TEAMPROJECT_TEAM_1_API UItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	//component
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* Canvas;
	UPROPERTY(meta = (BindWidget))
	USizeBox* BackgroundSizeBox;
	UPROPERTY(meta = (BindWidget))
	UBorder* BackgroundBorder;
	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	APlayerCharacter* CharacterRef;
	AFPSItemBase* Item;
	
	FVector2D Size;

	virtual void NativeConstruct() override;


	//drag drop ÇÔ¼ö
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

public:
	void Refresh(AActor* ItemToAdd);
};
