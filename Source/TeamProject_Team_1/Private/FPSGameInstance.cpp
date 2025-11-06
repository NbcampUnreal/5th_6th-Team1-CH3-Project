// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGameInstance.h"

UFPSGameInstance::UFPSGameInstance()
{
	TotalMoney = 0;
	CurrentLevelIndex = 0;
	SavedHP = 100;
}

void UFPSGameInstance::AddToScore(int32 Amount)
{
	TotalMoney += Amount;
}

void UFPSGameInstance::SaveHP(float HP)
{
	SavedHP = HP;
}

void UFPSGameInstance::ResetInventory()
{
	SavedInventory.Empty();
	SavedWeight = 0.f;
}
