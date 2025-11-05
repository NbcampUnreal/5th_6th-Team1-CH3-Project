// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "EnemyWall.generated.h"

/**
 * 
 */
UCLASS()
class TEAMPROJECT_TEAM_1_API AEnemyWall : public AEnemyBase
{
	GENERATED_BODY()

public:
	AEnemyWall();

	virtual void BeginPlay() override;
};
