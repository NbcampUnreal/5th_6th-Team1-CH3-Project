#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawnVolume.h"
#include "ItemSpawnVolume.h"
#include "FPSDungeonGenerator.generated.h"


USTRUCT()
struct FIntRectSimple
{
	GENERATED_BODY()

	int32 MinX = 0, MinY = 0, MaxX = 0, MaxY = 0;

	FIntRectSimple() {}
	FIntRectSimple(int32 InMinX, int32 InMinY, int32 InMaxX, int32 InMaxY)
		: MinX(InMinX), MinY(InMinY), MaxX(InMaxX), MaxY(InMaxY) {
	}

	int32  Width()  const { return MaxX - MinX; }
	int32  Height() const { return MaxY - MinY; }
	FIntPoint Center() const { return FIntPoint((MinX + MaxX) / 2, (MinY + MaxY) / 2); }
	bool IsValid() const { return MaxX > MinX && MaxY > MinY; }

	bool Intersect(const FIntRectSimple& Other) const
	{
		return !(MaxX <= Other.MinX || MinX >= Other.MaxX || MaxY <= Other.MinY || MinY >= Other.MaxY);
	}
};

USTRUCT()
struct FHallwaySeg
{
	GENERATED_BODY()
	FIntRectSimple Rect;
	FHallwaySeg() {}
	FHallwaySeg(const FIntRectSimple& InRect) : Rect(InRect) {}
};

struct FBSPNode
{
	FIntRectSimple Rect;
	FIntRectSimple Room;
	TUniquePtr<FBSPNode> Left;
	TUniquePtr<FBSPNode> Right;

	bool bHorizontalSplit = false;
	int32 SplitPos = 0;

	FBSPNode(const FIntRectSimple& InRect) : Rect(InRect) {}
	bool IsLeaf() const { return !Left && !Right; }
};


UCLASS()
class TEAMPROJECT_TEAM_1_API AFPSDungeonGenerator : public AActor
{
	GENERATED_BODY()

public:
	AFPSDungeonGenerator();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "BSP|Map")
	int32 MapWidth = 7000;

	UPROPERTY(EditAnywhere, Category = "BSP|Map")
	int32 MapHeight = 7000;

	UPROPERTY(EditAnywhere, Category = "BSP|Leaf")
	int32 MinLeafSize = 1000;

	UPROPERTY(EditAnywhere, Category = "BSP|Room")
	int32 MinRoomSize = 800;

	UPROPERTY(EditAnywhere, Category = "BSP|Room")
	int32 MaxRoomSize = 1800;

	UPROPERTY(EditAnywhere, Category = "BSP|Room")
	int32 TargetRoomCount = 10;

	UPROPERTY(EditAnywhere, Category = "BSP|Room")
	int32 RoomPadding = 400;

	UPROPERTY(EditAnywhere, Category = "BSP|Hallway")
	int32 HallwayWidth = 400;

	UPROPERTY(EditAnywhere, Category = "BSP|Hallway")
	int32 SplitGap = 400;

	TArray<FIntRectSimple> Rooms;
	TArray<FHallwaySeg> HallwayRects;

	UPROPERTY(EditAnywhere, Category = "Actors|Wall")
	TSubclassOf<AActor> WallClass;

	UPROPERTY(EditAnywhere, Category = "Actors|Floor")
	TSubclassOf<AActor> FloorClass;

	UPROPERTY(EditAnywhere, Category = "Actors|HallWall")
	TSubclassOf<AActor> HallWallClass;

	UPROPERTY(EditAnywhere, Category = "Actors|Door")
	TSubclassOf<AActor> DoorClass;

	UPROPERTY(EditAnywhere, Category = "Actors|Shop")
	TSubclassOf<AActor> ShopClass;

	FVector WallSize;
	FVector HallWallSize;
	FVector FloorSize;

	TSet<FIntPoint> RoomTiles;
	TSet<FIntPoint> HallTiles;

	void UpdateMeshSizes();

	UPROPERTY(EditAnywhere, Category = "Enemy Spawning")
	TSubclassOf<class AEnemySpawnVolume> EnemySpawnVolumeClass;

	UPROPERTY(EditAnywhere, Category = "Item Spawning")
	TSubclassOf<class AItemSpawnVolume> ItemSpawnVolumeClass;
private:
	void GenerateDungeonBSP();
	bool SplitNode(FBSPNode* Node);
	void CreateRooms(FBSPNode* Node);
	void GenerateHallways(FBSPNode* Node);
	FBSPNode* FindLeafWithRoom(FBSPNode* Node);
	void SpawnCharacter();
	void SpawnEnemyVolumes();
	void SpawnItemVolumes();
	void SpawnShop();
	void SpawnAll();
	void BuildRoom(const FIntRectSimple& R);
	void BuildHallRect(const FHallwaySeg& H);
	void GenerateWallsSeparated();
	void GenerateWallsFromTiles(
		const TSet<FIntPoint>& MainTiles,
		const TSet<FIntPoint>& NeighborTiles,
		TSubclassOf<AActor> WallType);
	void GenerateDoors();

	FVector ToWorld(const FIntPoint& P) const { return GetActorLocation() + FVector(P.X, P.Y, 0.f); }
};
