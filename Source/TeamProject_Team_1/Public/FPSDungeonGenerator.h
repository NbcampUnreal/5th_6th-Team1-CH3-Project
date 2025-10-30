#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FPSDungeonGenerator.generated.h"

USTRUCT()
struct FIntRectSimple
{
	GENERATED_BODY()
	int32 MinX = 0, MinY = 0, MaxX = 0, MaxY = 0;
	FIntRectSimple() {}
	FIntRectSimple(int32 InMinX, int32 InMinY, int32 InMaxX, int32 InMaxY)
		:MinX(InMinX), MinY(InMinY), MaxX(InMaxX), MaxY(InMaxY) {
	}

	int32  Width()  const { return MaxX - MinX; }
	int32  Height() const { return MaxY - MinY; }
	FIntPoint Center() const { return FIntPoint((MinX + MaxX) / 2, (MinY + MaxY) / 2); }
	bool    IsValid() const { return MaxX > MinX && MaxY > MinY; }
};

USTRUCT()
struct FHallwaySeg
{
	GENERATED_BODY()
	FIntRectSimple Rect;
	FHallwaySeg() {}
	FHallwaySeg(const FIntRectSimple& In) : Rect(In) {}
};

UCLASS()
class TEAMPROJECT_TEAM_1_API AFPSDungeonGenerator : public AActor
{
	GENERATED_BODY()

public:
	AFPSDungeonGenerator();

protected:
	virtual void BeginPlay() override;


	UPROPERTY(EditAnywhere, Category = "BSP|Map")   int32 MapWidth = 8000;
	UPROPERTY(EditAnywhere, Category = "BSP|Map")   int32 MapHeight = 8000;
	UPROPERTY(EditAnywhere, Category = "BSP|Leaf")  int32 MinLeafSize = 2000;
	UPROPERTY(EditAnywhere, Category = "BSP|Room")  int32 RoomPadding = 200;
	UPROPERTY(EditAnywhere, Category = "BSP|Hall")  int32 HallwayWidth = 500; 

	UPROPERTY(VisibleAnywhere, Category = "Result|Rooms")    TArray<FIntRectSimple> Rooms;
	UPROPERTY(VisibleAnywhere, Category = "Result|Hallway")  TArray<FHallwaySeg>     HallwayRects;


	UPROPERTY(EditAnywhere, Category = "Actors|Room") TSubclassOf<AActor> RoomWallClass;
	UPROPERTY(EditAnywhere, Category = "Actors|Room") float RoomWallUnit = 500.f;
	UPROPERTY(EditAnywhere, Category = "Actors|Room") float RoomWallZ = 0.f;

	UPROPERTY(EditAnywhere, Category = "Actors|Hall") TSubclassOf<AActor> HallSideWallClass;
	UPROPERTY(EditAnywhere, Category = "Actors|Hall") float HallSideUnit = 500.f;
	UPROPERTY(EditAnywhere, Category = "Actors|Hall") float HallSideZ = 0.f;

	UPROPERTY(EditAnywhere, Category = "Actors|Floor") TSubclassOf<AActor> FloorClass;
	UPROPERTY(EditAnywhere, Category = "Actors|Floor") float FloorTileX = 200.f;
	UPROPERTY(EditAnywhere, Category = "Actors|Floor") float FloorTileY = 200.f;
	UPROPERTY(EditAnywhere, Category = "Actors|Floor") float FloorZ = 0.f;

private:
	void GenerateDungeonBSP();
	void GenerateHallwaysBetweenRooms();

	void SpawnAll();
	void BuildRoom(const FIntRectSimple& R);
	void BuildHallRect(const FHallwaySeg& H);
	void BuildRectWalls(const FIntRectSimple& R, TSubclassOf<AActor> WallClass, float UnitLen, float ZOfs);
	void TileWallAlongLine(TSubclassOf<AActor> WallClass, const FVector& A, const FVector& B, float UnitLen, float YawDeg, float ZOfs);
	void TileFloorInRect(const FIntRectSimple& RLocal);

	FVector ToWorld(const FIntPoint& P) const { return GetActorLocation() + FVector(P.X, P.Y, 0.f); }
	FVector ToWorldCenter(const FIntRectSimple& R) const { return ToWorld(R.Center()); }
	FIntPoint ClosestPerimeterPoint(const FIntRectSimple& From, const FIntRectSimple& To) const;
	FIntRectSimple MakeRectFromCenterAndSize(const FIntPoint& Center, int32 HalfW, int32 HalfH) const;
};
