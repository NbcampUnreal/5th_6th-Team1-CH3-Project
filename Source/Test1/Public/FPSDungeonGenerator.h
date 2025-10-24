#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FPSDungeonGenerator.generated.h" 

USTRUCT()
struct FDungeonRoom
{
	GENERATED_BODY()

	FVector2D GridPos;
	TArray<FVector2D> ConnectedRooms;
};

UCLASS()
class TEST1_API AFPSDungeonGenerator : public AActor
{
	GENERATED_BODY()

public:
	AFPSDungeonGenerator();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Dungeon Settings")
	int32 TargetRoomCount = 12;

	UPROPERTY(EditAnywhere, Category = "Dungeon Settings")
	float RoomSpacing = 1800.f;

	UPROPERTY(EditAnywhere, Category = "Dungeon Settings")
	TSubclassOf<AActor> RoomClass;

private:
	UFUNCTION()
	void GenerateDungeon();

	TMap<FVector2D, FDungeonRoom> RoomMap;
};
