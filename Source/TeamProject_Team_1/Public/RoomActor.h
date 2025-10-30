#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoomActor.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API ARoomActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ARoomActor();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Room")
	USceneComponent* Root;
	UPROPERTY(VisibleAnywhere, Category = "Room")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(EditAnywhere, Category = "Room")
	TSubclassOf<AActor> RoomActorClass;
};
