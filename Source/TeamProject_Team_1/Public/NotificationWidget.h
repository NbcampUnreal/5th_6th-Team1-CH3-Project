#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NotificationWidget.generated.h"

class UTextBlock;
class UWidgetAnimation;
class UImage;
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

public:
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* SlideOpenAnim;
	
	void PlayItemGetAnimation(AFPSItemBase* AddToItem);
};
