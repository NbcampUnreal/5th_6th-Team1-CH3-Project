#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "EnemyZombie.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AEnemyZombie : public AEnemyBase
{
	GENERATED_BODY()
public:
	AEnemyZombie();

	virtual void BeginPlay() override;
};
