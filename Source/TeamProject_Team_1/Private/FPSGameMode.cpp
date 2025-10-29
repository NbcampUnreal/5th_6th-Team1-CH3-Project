// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameMode.h"
#include "FPSGameState.h"


//#include "FPSCharacter.h"
//#include "FPSPlayerController.h"

AFPSGameMode::AFPSGameMode()
{
	DefaultPawnClass = AFPSGameMode::StaticClass();
	GameStateClass = AFPSGameState::StaticClass();

	//PlayerControllerClass = AFPSPlayerController::StaticClass();
}
