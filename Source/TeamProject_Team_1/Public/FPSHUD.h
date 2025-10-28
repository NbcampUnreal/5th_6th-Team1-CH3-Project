#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FPSHUD.generated.h"

class UTextBlock;
class UProgressBar;
class UNotificationWidget;
class UVerticalBox;
class APlayerCharacter;
class AFPSItemBase;

UCLASS()
class TEAMPROJECT_TEAM_1_API UFPSHUD : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* PB_Stamina;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* PB_HealthBar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	TSubclassOf<UNotificationWidget> NotificationWidgetClass;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* VB_NotificationBox;

	APlayerCharacter* CharacterRef;

	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FireSpreadAnim;

	void PlayFireAnimation();

	void ShowItemNotification(AFPSItemBase* AddToItem);

	void SetHealthBar();
	void SetStaminaBar();
	
};
