// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameModeBase.h"
#include "FPSPlayerController.h"

AFPSGameModeBase::AFPSGameModeBase()
{
	PlayerControllerClass = AFPSPlayerController::StaticClass();
}