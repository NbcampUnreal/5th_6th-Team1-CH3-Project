#include "GameOverWidget.h"
#include "FPSPlayerController.h"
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
