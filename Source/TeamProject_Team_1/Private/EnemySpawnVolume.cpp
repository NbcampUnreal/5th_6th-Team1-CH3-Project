// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawnVolume.h"

AEnemySpawnVolume::AEnemySpawnVolume()
{
}

void AEnemySpawnVolume::BeginPlay()
{
	Super::BeginPlay();

	if (EnemyClass)
	{
		for (int32 i = 0; i < MaxSpawnCount; ++i)
		{
			SpawnObject(EnemyClass);
			CurrentSpawned++;
		}
	}
}
