// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameModeBase.h"
#include "FPSGameState.h"
#include "FPSPlayerController.h"
#include "PlayerCharacter.h"

AFPSGameModeBase::AFPSGameModeBase()
{
	PlayerControllerClass = AFPSPlayerController::StaticClass();
	DefaultPawnClass = APlayerCharacter::StaticClass();
	//GameStateClass = AFPSGameState::StaticClass();
}