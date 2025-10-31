#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NotificationType.h"
#include "NotificationWidget.generated.h"

class UTextBlock;
class UWidgetAnimation;
class UImage;
class UBorder;
class AFPSItemBase;

UCLASS()
class TEAMPROJECT_TEAM_1_API UNotificationWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_ItemName;

	UPROPERTY(meta = (BindWidget))
	UImage* IMG_Icon;

	UPROPERTY(meta = (BindWidget))
	UBorder* BackgroundBorder;

public:
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* SlideOpenAnim;
	
	void PlayItemNotiAnimation(AFPSItemBase* AddToItem, ENotificationType NotiType);
};
