// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "EnemyAssassin.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AEnemyAssassin : public AEnemyBase
{
	GENERATED_BODY()

public:
	AEnemyAssassin();

	virtual void BeginPlay() override;
	
};
