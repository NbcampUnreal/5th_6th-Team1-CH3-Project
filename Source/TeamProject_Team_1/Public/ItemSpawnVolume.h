// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseSpawnVolume.h"
#include "ItemSpawnVolume.generated.h"

/**
 * 
 */
UCLASS()
class TEST1_API AItemSpawnVolume : public ABaseSpawnVolume
{
	GENERATED_BODY()

public:
	AItemSpawnVolume();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<AActor> ItemClass;
};
