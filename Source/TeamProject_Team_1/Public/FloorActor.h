
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FloorActor.generated.h"

UCLASS()
class TEST1_API AFloorActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AFloorActor();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Floor")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, Category = "Floor")
	UStaticMeshComponent* StaticMeshComp;

};
