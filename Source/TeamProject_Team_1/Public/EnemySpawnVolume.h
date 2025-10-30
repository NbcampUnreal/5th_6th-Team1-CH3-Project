
#pragma once

#include "CoreMinimal.h"
#include "BaseSpawnVolume.h"
#include "EnemySpawnVolume.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AEnemySpawnVolume : public ABaseSpawnVolume
{
	GENERATED_BODY()
	
public:
	AEnemySpawnVolume();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<AActor> EnemyClass;
};
