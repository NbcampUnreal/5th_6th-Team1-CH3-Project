#include "GameOverWidget.h"
#include "FPSPlayerController.h"
#include "FPSGameInstance.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"

void UGameOverWidget::PlayGameOverUI()
{
	AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

	if (PlayerController)
	{
		UGameplayStatics::SetGamePaused(GetWorld(), true);

		PlayerController->SetInputMode(FInputModeUIOnly());
		PlayerController->bShowMouseCursor = true;
	}
	
	if (GameOverAnim)
	{
		PlayAnimation(GameOverAnim, 0.f, 1);
	}

	if (GameOverSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), GameOverSound, 1.f);
	}
}

void UGameOverWidget::PlayGameCompleteUI()
{
	AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

	if (PlayerController)
	{
		UGameplayStatics::SetGamePaused(GetWorld(), true);

		PlayerController->SetInputMode(FInputModeUIOnly());
		PlayerController->bShowMouseCursor = true;
	}

	if (Text_GameOver)
	{
		Text_GameOver->SetText(FText::FromString(TEXT("Mission Complete")));
		Text_GameOver->SetColorAndOpacity(FSlateColor(FLinearColor::Green));
	}

	if (GameOverAnim)
	{
		PlayAnimation(GameOverAnim, 0.f, 1);
	}

	if (GameCompleteSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), GameCompleteSound, 1.f);
	}
}

void UGameOverWidget::PlayLevelCompleteUI()
{
	AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

	if (PlayerController)
	{
		PlayerController->SetInputMode(FInputModeGameAndUI());
		PlayerController->bShowMouseCursor = true;
	}

	if (VB_Menu)
	{
		VB_Menu->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (Text_GameOver)
	{
		Text_GameOver->SetText(FText::FromString(TEXT("Mission Complete")));
		Text_GameOver->SetColorAndOpacity(FSlateColor(FLinearColor::Green));
	}

	if (LevelCompleteAnim)
	{
		PlayAnimation(LevelCompleteAnim, 0.f, 1);
	}

	if (GameCompleteSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), GameCompleteSound, 1.f);
	}
}

void UGameOverWidget::OnRestartClicked()
{
	if (UWorld* World = GetWorld())
	{
		if (UGameplayStatics::IsGamePaused(World))
		{
			UGameplayStatics::SetGamePaused(World, false);
		}

		if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0))
		{
			FInputModeGameOnly InputMode;
			PC->SetInputMode(InputMode);
			PC->bShowMouseCursor = false;
		}

		if (UFPSGameInstance* GI = Cast<UFPSGameInstance>(UGameplayStatics::GetGameInstance(World)))
		{
			GI->CurrentLevelIndex = 0;
			GI->TotalMoney = 0;
			GI->SavedHP = 100.f;
			GI->ResetInventory();
		}

		FName LevelToLoad = FName(TEXT("Level_1"));
		UE_LOG(LogTemp, Warning, TEXT("Opening level: %s"), *LevelToLoad.ToString());

		UGameplayStatics::OpenLevel(World, LevelToLoad);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("World is NULL in OnRestartClicked!"));
	}
}