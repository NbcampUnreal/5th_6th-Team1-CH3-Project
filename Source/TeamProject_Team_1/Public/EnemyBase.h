// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "EnemyBase.generated.h"



UCLASS(Abstract)
class TEAMPROJECT_TEAM_1_API AEnemyBase : public ACharacterBase
{
	GENERATED_BODY()
public:
	AEnemyBase();

protected:

	virtual ~AEnemyBase() = default;

	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser
	)override;
};
