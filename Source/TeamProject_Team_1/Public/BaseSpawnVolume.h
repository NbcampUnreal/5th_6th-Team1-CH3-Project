// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseSpawnVolume.generated.h"

class UBoxComponent;

UCLASS()
class TEAMPROJECT_TEAM_1_API ABaseSpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:
	ABaseSpawnVolume();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category="Spawning")
	UBoxComponent* SpawningBox;

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	FVector GetRandomPointInVolume() const;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 MaxSpawnCount = 10;
	int32 CurrentSpawned = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<AActor> DefaultSpawnClass;

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void SpawnObject(TSubclassOf<AActor> Class);
	

};
