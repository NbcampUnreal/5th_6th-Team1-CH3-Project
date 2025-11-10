// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "FPSHUD.h"
#include "GameFramework/PlayerController.h"

AFPSPlayerController::AFPSPlayerController() :
	CharacterIMC(nullptr)
{
}

void AFPSPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (CharacterIMC)
			{
				Subsystem->AddMappingContext(CharacterIMC, 0);
			}
		}
	}

	HUDWidgetRef = CreateWidget<UFPSHUD>(this, HUDWidgetClass);

	if (HUDWidgetRef)
	{
		HUDWidgetRef->AddToViewport();
	}
	
	bShowMouseCursor = false;
	bEnableClickEvents = false;
	bEnableMouseOverEvents = true;
	SetInputMode(FInputModeGameOnly());
}

void AFPSPlayerController::ShowGameOverUI()
{
	if (!GameOverUIClass) return;

	UGameOverWidget* GameOverUI = CreateWidget<UGameOverWidget>(this, GameOverUIClass);

	if (GameOverUI)
	{
		HUDWidgetRef->RemoveFromParent();

		GameOverUI->PlayGameOverUI();
		GameOverUI->AddToViewport();
	}
}

void AFPSPlayerController::ShowGameCompleteUI()
{
	if (!GameOverUIClass) return;

	UGameOverWidget* GameOverUI = CreateWidget<UGameOverWidget>(this, GameOverUIClass);

	if (GameOverUI)
	{
		HUDWidgetRef->RemoveFromParent();

		GameOverUI->PlayGameCompleteUI();
		GameOverUI->AddToViewport();
	}
}

void AFPSPlayerController::ShowLevelCompleteUI()
{
	if (!GameOverUIClass) return;

	UGameOverWidget* GameOverUI = CreateWidget<UGameOverWidget>(this, GameOverUIClass);

	if (GameOverUI)
	{
		HUDWidgetRef->RemoveFromParent();

		GameOverUI->PlayLevelCompleteUI();
		GameOverUI->AddToViewport();
	}
}
