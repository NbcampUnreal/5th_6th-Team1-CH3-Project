#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HallwayActor.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AHallwayActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AHallwayActor();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Hallway")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, Category="Hallway")
	UStaticMeshComponent* StaticMeshComp;

};
