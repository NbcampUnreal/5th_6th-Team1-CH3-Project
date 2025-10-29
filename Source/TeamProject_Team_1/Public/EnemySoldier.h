
#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "EnemySoldier.generated.h"



UCLASS()
class TEAMPROJECT_TEAM_1_API AEnemySoldier : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AEnemySoldier();
protected:
	virtual void BeginPlay() override;
};
