#pragma once

#include "CoreMinimal.h"
#include "StatusIconType.h"
#include "NotificationType.h"
#include "Blueprint/UserWidget.h"
#include "FPSHUD.generated.h"

class UTextBlock;
class UProgressBar;
class UNotificationWidget;
class UVerticalBox;
class UImage;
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

	UPROPERTY(meta = (BindWidget))
	UImage* IMG_Tired;

	UPROPERTY(meta = (BindWidget))
	UImage* IMG_SpeedDown;

	UPROPERTY(meta = (BindWidget))
	UImage* IMG_SpeedUp;

	UPROPERTY(meta = (BindWidget))
	UImage* IMG_OverWeight;

	UPROPERTY(meta = (BindWidget))
	UImage* IMG_StaminaUp;

	UPROPERTY(meta = (BindWigdet))
	UTextBlock* Text_Mission;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_Ammo;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_Time;

	APlayerCharacter* CharacterRef;

	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnTimerUpdated(int32 RemainingTime);

	UFUNCTION()
	void OnWeaponEquipped(AWeapon* NewWeapon);

	AWeapon* WeaponRef;

public:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FireSpreadAnim;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* HitAnim;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* KillAnim;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* DamageAnim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* HitSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* KillSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SellSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* InventorySound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* TakeDamageSound;

	void PlayFireAnimation();

	void PlayHitAnimation();
	void PlayKillAnimation();

	void PlayDamageAnimation();

	void PlaySellSound();
	void PlayInventorySound();

	void ShowItemNotification(AFPSItemBase* AddToItem, ENotificationType NotiType);

	void SetHealthBar();
	void SetStaminaBar();
	void SetMission();
	void SetAmmo();

	void SetIconVisibility(EStatusIconType IconType, bool bVisible);
	
};
