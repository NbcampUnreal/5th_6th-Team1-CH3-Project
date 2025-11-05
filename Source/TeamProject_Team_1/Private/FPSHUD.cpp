#include "FPSHUD.h"
#include "PlayerCharacter.h"
#include "FPSPlayerController.h"
#include "FPSItemBase.h"
#include "NotificationWidget.h"
#include "StatusIconType.h"
#include "Weapon.h"
#include "FPSGameState.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"

void UFPSHUD::NativeConstruct()
{
	Super::NativeConstruct();

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (PlayerController)
	{
		CharacterRef = Cast<APlayerCharacter>(PlayerController->GetPawn());
	}

	if (CharacterRef)
	{
		CharacterRef->OnWeaponEquipped.AddDynamic(this, &UFPSHUD::OnWeaponEquipped);
	}

	if (AFPSGameState* GameState = Cast<AFPSGameState>(UGameplayStatics::GetGameState(this)))
	{
		GameState->OnTimerUpdated.AddDynamic(this, &UFPSHUD::OnTimerUpdated);

		OnTimerUpdated(GameState->TimerTime);
	}

	SetHealthBar();
	SetStaminaBar();
	SetMission();
}

void UFPSHUD::OnTimerUpdated(int32 RemainingTime)
{
	int32 Min = RemainingTime / 60;
	int32 Sec = RemainingTime % 60;

	FString FormatTime = FString::Printf(TEXT("%02d:%02d"), Min, Sec);

	if (Text_Time)
	{
		Text_Time->SetText(FText::FromString(FormatTime));
	}
}

void UFPSHUD::OnWeaponEquipped(AWeapon* NewWeapon)
{
	WeaponRef = NewWeapon;
	SetAmmo();
}

void UFPSHUD::PlayFireAnimation()
{
	if (FireSpreadAnim)
	{
		PlayAnimation(FireSpreadAnim, 0.f, 1);
	}
}

void UFPSHUD::PlayHitAnimation()
{
	if (HitAnim)
	{
		PlayAnimation(HitAnim, 0.f, 1);
	}

	if (HitSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), HitSound, 1.f);
	}
}

void UFPSHUD::PlayKillAnimation()
{
	if (KillAnim)
	{
		PlayAnimation(KillAnim, 0.f, 1);
	}

	if (KillSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), KillSound, 1.f);
	}
}

void UFPSHUD::PlayDamageAnimation()
{
	if (DamageAnim)
	{
		PlayAnimation(DamageAnim, 0.f, 1);
	}

	if (KillSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), TakeDamageSound, 1.f);
	}
}

void UFPSHUD::PlaySellSound()
{
	if (SellSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), SellSound, 1.f);
	}
}

void UFPSHUD::PlayInventorySound()
{
	if (InventorySound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), InventorySound, 1.f);
	}
}

void UFPSHUD::ShowItemNotification(AFPSItemBase* AddToItem, ENotificationType NotiType)
{
	if (!VB_NotificationBox) return;

	if (!NotificationWidgetClass) return;

	UNotificationWidget* NotiWidget = CreateWidget<UNotificationWidget>(this, NotificationWidgetClass);

	if (!NotiWidget) return;

	NotiWidget->PlayItemNotiAnimation(AddToItem , NotiType);

	VB_NotificationBox->AddChildToVerticalBox(NotiWidget);

	FTimerHandle ItemNotiTimer;

	GetWorld()->GetTimerManager().SetTimer(ItemNotiTimer, [NotiWidget]()
		{
			if (!NotiWidget) return;

			if (NotiWidget->SlideOpenAnim)
			{
				NotiWidget->PlayAnimation(NotiWidget->SlideOpenAnim, 0.f, 1, EUMGSequencePlayMode::Reverse);
			}

			FTimerHandle RemoveTimer;
			float AnimLength = NotiWidget->SlideOpenAnim ? NotiWidget->SlideOpenAnim->GetEndTime() : 0.5f;

			NotiWidget->GetWorld()->GetTimerManager().SetTimer(RemoveTimer, [NotiWidget]()
				{
					if (NotiWidget)
					{
						NotiWidget->RemoveFromParent();
					}
				}, AnimLength, false);

		}, 2.f, false);
}

void UFPSHUD::SetHealthBar()
{
	if (!PB_HealthBar || !CharacterRef)
		return;

	float Ratio = CharacterRef->HP / CharacterRef->MaxHP;

	PB_HealthBar->SetPercent(Ratio);
}

void UFPSHUD::SetStaminaBar()
{
	if (!PB_Stamina || !CharacterRef)
		return;

	float Ratio = CharacterRef->CurrentStamina / CharacterRef->MaxStamina;

	PB_Stamina->SetPercent(Ratio);

	if (Ratio > 0.6f)
	{
		PB_Stamina->SetFillColorAndOpacity(FLinearColor(0.0f, 0.8f, 0.0f, 1.0f));
	}
	else if (Ratio > 0.3f)
	{
		PB_Stamina->SetFillColorAndOpacity(FLinearColor(1.0f, 0.8f, 0.0f, 1.0f));
	}
	else
	{
		PB_Stamina->SetFillColorAndOpacity(FLinearColor(0.9f, 0.0f, 0.0f, 1.0f));
	}
}

void UFPSHUD::SetMission()
{
	if (!Text_Mission || !CharacterRef)
		return;

	Text_Mission->SetText(FText::Format(FText::FromString(TEXT("$ {0}/100")), FText::AsNumber(CharacterRef->GetMoney())));
}

void UFPSHUD::SetAmmo()
{
	if (!WeaponRef) return;
	
	if (Text_Ammo)
	{
		Text_Ammo->SetText(FText::Format(
			FText::FromString(TEXT("{0}/{1}")), 
			FText::AsNumber(CharacterRef->GetWeaponRef()->CurrentBullet), 
			FText::AsNumber(CharacterRef->GetWeaponRef()->MaxBullet)));
	}
}

void UFPSHUD::SetIconVisibility(EStatusIconType IconType, bool bVisible)
{
	ESlateVisibility NewVisibility = bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;

	switch (IconType)
	{
	case EStatusIconType::Tired:
		IMG_Tired->SetVisibility(NewVisibility);
		break;
	case EStatusIconType::SpeedDown:
		IMG_SpeedDown->SetVisibility(NewVisibility);
		break;
	case EStatusIconType::SpeedUp:
		IMG_SpeedUp->SetVisibility(NewVisibility);
		break;
	case EStatusIconType::OverWeight:
		IMG_OverWeight->SetVisibility(NewVisibility);
		break;
	case EStatusIconType::StaminaUp:
		IMG_StaminaUp->SetVisibility(NewVisibility);
		break;
	default:
		break;
	}
}
