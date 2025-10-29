// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameInstance.h"

UFPSGameInstance::UFPSGameInstance()
{
	TotalScore = 0;
	CurrentLevelIndex = 0;
}

void UFPSGameInstance::AddToScore(int32 Amount)
{
	TotalScore += Amount;
}