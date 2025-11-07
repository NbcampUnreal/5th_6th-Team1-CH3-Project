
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

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Weapon")
	float DamageDecrease = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float FirRateDecrease = 2.f;

	virtual void BeginPlay() override;
};
