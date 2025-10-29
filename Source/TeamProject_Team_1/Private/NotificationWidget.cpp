#include "NotificationWidget.h"
#include "FPSItemBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UNotificationWidget::PlayItemGetAnimation(AFPSItemBase* AddToItem)
{
	if (Text_ItemName)
	{
		Text_ItemName->SetText(FText::Format(FText::FromString(TEXT("Acquired: {0}")), FText::FromName(AddToItem->ItemData.ItemID)));
	}

	if (IMG_Icon)
	{
		IMG_Icon->SetBrushFromTexture(AddToItem->ItemData.Icon);
	}
	
	if (SlideOpenAnim)
	{
		PlayAnimation(SlideOpenAnim, 0.f, 1);
	}
}