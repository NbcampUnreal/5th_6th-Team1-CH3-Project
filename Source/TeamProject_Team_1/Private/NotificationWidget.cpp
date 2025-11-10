#include "NotificationWidget.h"
#include "FPSItemBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"

void UNotificationWidget::PlayItemNotiAnimation(AFPSItemBase* AddToItem, ENotificationType NotiType)
{
	switch (NotiType)
	{
	case ENotificationType::Get:
		if (Text_ItemName)
		{
			Text_ItemName->SetText(FText::Format(FText::FromString(TEXT("Acquired: {0}")), FText::FromName(AddToItem->ItemData.ItemID)));
		}

		if (BackgroundBorder)
		{
			BackgroundBorder->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.3f));
		}
		break;
	case ENotificationType::Sell:
		if (Text_ItemName)
		{
			Text_ItemName->SetText(FText::Format(FText::FromString(TEXT("Sell: {0}")), FText::FromName(AddToItem->ItemData.ItemID)));
		}

		if (BackgroundBorder)
		{
			BackgroundBorder->SetBrushColor(FLinearColor(1.f, 1.f, 0.f, 0.3f));
		}
		break;
	case ENotificationType::Use:
		if (Text_ItemName)
		{
			Text_ItemName->SetText(FText::Format(FText::FromString(TEXT("Use: {0}")), FText::FromName(AddToItem->ItemData.ItemID)));
		}

		if (BackgroundBorder)
		{
			BackgroundBorder->SetBrushColor(FLinearColor(0.f, 1.f, 0.f, 0.3f));
		}
		break;
	case ENotificationType::NoSpace:
		if (Text_ItemName)
		{
			Text_ItemName->SetText(FText::FromString(TEXT("Not Enough Space")));
		}

		if (BackgroundBorder)
		{
			BackgroundBorder->SetBrushColor(FLinearColor(1.f, 0.f, 0.f, 0.3f));
		}
	default:
		break;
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