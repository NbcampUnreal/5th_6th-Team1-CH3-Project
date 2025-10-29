// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemSpawnVolume.h"

AItemSpawnVolume::AItemSpawnVolume()
{
}

void AItemSpawnVolume::BeginPlay()
{
	Super::BeginPlay();

	if (ItemClass)
	{
		for (int32 i = 0; i < MaxSpawnCount; ++i)
		{
			SpawnObject(ItemClass);
			CurrentSpawned++;
		}
	}
}
