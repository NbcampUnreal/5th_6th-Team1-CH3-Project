#include "FPSDungeonGenerator.h"
#include "FPSGameState.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "DrawDebugHelpers.h"

AFPSDungeonGenerator::AFPSDungeonGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AFPSDungeonGenerator::BeginPlay()
{
	Super::BeginPlay();

	AFPSGameState* GameState = GetWorld()->GetGameState<AFPSGameState>();
	float LevelScale = GameState ? GameState->GetLevelScale() : 1.0f;

	MapWidth *= LevelScale;
	MapHeight *= LevelScale;
	TargetRoomCount = FMath::Clamp(FMath::RoundToInt(TargetRoomCount * LevelScale), 8, 30);

	MinRoomSize = FMath::RoundToInt(MinRoomSize * (0.8f + LevelScale * 0.4f));
	MaxRoomSize = FMath::RoundToInt(MaxRoomSize * (0.8f + LevelScale * 0.8f));

	UpdateMeshSizes();
	GenerateDungeonBSP();
	SpawnAll();
}

void AFPSDungeonGenerator::UpdateMeshSizes()
{
	WallSize = FVector(400.f);
	FloorSize = FVector(400.f);
	HallWallSize = FVector(400.f);

	if (WallClass)
	{
		AActor* TempWall = GetWorld()->SpawnActor<AActor>(WallClass, FVector::ZeroVector, FRotator::ZeroRotator);
		if (TempWall)
		{
			TArray<UStaticMeshComponent*> Components;
			TempWall->GetComponents<UStaticMeshComponent>(Components);
			if (Components.Num() > 0 && Components[0]->GetStaticMesh())
				WallSize = Components[0]->GetStaticMesh()->GetBounds().BoxExtent * 2.f;
			TempWall->Destroy();
		}
	}

	if (FloorClass)
	{
		AActor* TempFloor = GetWorld()->SpawnActor<AActor>(FloorClass, FVector::ZeroVector, FRotator::ZeroRotator);
		if (TempFloor)
		{
			TArray<UStaticMeshComponent*> Components;
			TempFloor->GetComponents<UStaticMeshComponent>(Components);
			if (Components.Num() > 0 && Components[0]->GetStaticMesh())
				FloorSize = Components[0]->GetStaticMesh()->GetBounds().BoxExtent * 2.f;
			TempFloor->Destroy();
		}
	}

	if (HallWallClass)
	{
		AActor* TempHallWall = GetWorld()->SpawnActor<AActor>(HallWallClass, FVector::ZeroVector, FRotator::ZeroRotator);
		if (TempHallWall)
		{
			TArray<UStaticMeshComponent*> Components;
			TempHallWall->GetComponents<UStaticMeshComponent>(Components);
			if (Components.Num() > 0 && Components[0]->GetStaticMesh())
				HallWallSize = Components[0]->GetStaticMesh()->GetBounds().BoxExtent * 2.f;
			TempHallWall->Destroy();
		}
	}
}

void AFPSDungeonGenerator::GenerateDungeonBSP()
{
	Rooms.Reset();
	HallwayRects.Reset();

	int32 HalfW = MapWidth / 2;
	int32 HalfH = MapHeight / 2;
	TUniquePtr<FBSPNode> Root = MakeUnique<FBSPNode>(FIntRectSimple(-HalfW, -HalfH, +HalfW, +HalfH));
	TArray<FBSPNode*> NodeList;
	NodeList.Add(Root.Get());

	while (NodeList.Num() < TargetRoomCount)
	{
		bool bSplitHappened = false;

		for (FBSPNode* Candidate : NodeList)
		{
			if (Candidate->IsLeaf() &&
				(Candidate->Rect.Width() > MinLeafSize * 2 || Candidate->Rect.Height() > MinLeafSize * 2))
			{
				if (SplitNode(Candidate))
				{
					NodeList.Add(Candidate->Left.Get());
					NodeList.Add(Candidate->Right.Get());
					bSplitHappened = true;
					break;
				}
			}
		}

		if (!bSplitHappened)
			break;
	}

	CreateRooms(Root.Get());
	GenerateHallways(Root.Get());
}

bool AFPSDungeonGenerator::SplitNode(FBSPNode* Node)
{
	if (!Node) return false;

	bool bSplitH = FMath::RandBool();
	Node->bHorizontalSplit = bSplitH;
	const int32 Gap = SplitGap;

	if (bSplitH)
	{
		int32 Min = Node->Rect.MinY + MinLeafSize + Gap;
		int32 Max = Node->Rect.MaxY - MinLeafSize - Gap;
		if (Max <= Min) return false;
		Node->SplitPos = FMath::RandRange(Min, Max);
		Node->Left = MakeUnique<FBSPNode>(FIntRectSimple(Node->Rect.MinX, Node->Rect.MinY, Node->Rect.MaxX, Node->SplitPos - Gap / 2));
		Node->Right = MakeUnique<FBSPNode>(FIntRectSimple(Node->Rect.MinX, Node->SplitPos + Gap / 2, Node->Rect.MaxX, Node->Rect.MaxY));
	}
	else
	{
		int32 Min = Node->Rect.MinX + MinLeafSize + Gap;
		int32 Max = Node->Rect.MaxX - MinLeafSize - Gap;
		if (Max <= Min) return false;
		Node->SplitPos = FMath::RandRange(Min, Max);
		Node->Left = MakeUnique<FBSPNode>(FIntRectSimple(Node->Rect.MinX, Node->Rect.MinY, Node->SplitPos - Gap / 2, Node->Rect.MaxY));
		Node->Right = MakeUnique<FBSPNode>(FIntRectSimple(Node->SplitPos + Gap / 2, Node->Rect.MinY, Node->Rect.MaxX, Node->Rect.MaxY));
	}
	return true;
}

void AFPSDungeonGenerator::CreateRooms(FBSPNode* Node)
{
	if (!Node) return;

	if (Node->IsLeaf())
	{
		int32 W = Node->Rect.Width();
		int32 H = Node->Rect.Height();
		int32 RW = FMath::Clamp(FMath::RandRange(MinRoomSize, MaxRoomSize), MinRoomSize, W - RoomPadding);
		int32 RH = FMath::Clamp(FMath::RandRange(MinRoomSize, MaxRoomSize), MinRoomSize, H - RoomPadding);
		int32 RX = FMath::RandRange(Node->Rect.MinX + RoomPadding, Node->Rect.MaxX - RW - RoomPadding);
		int32 RY = FMath::RandRange(Node->Rect.MinY + RoomPadding, Node->Rect.MaxY - RH - RoomPadding);

		Node->Room = FIntRectSimple(RX, RY, RX + RW, RY + RH);
		Rooms.Add(Node->Room);
	}
	else
	{
		CreateRooms(Node->Left.Get());
		CreateRooms(Node->Right.Get());
	}
}

FBSPNode* AFPSDungeonGenerator::FindLeafWithRoom(FBSPNode* Node)
{
	if (!Node) return nullptr;
	if (Node->IsLeaf() && Node->Room.IsValid()) return Node;
	if (Node->Left) if (auto* Found = FindLeafWithRoom(Node->Left.Get())) return Found;
	if (Node->Right) if (auto* Found = FindLeafWithRoom(Node->Right.Get())) return Found;
	return nullptr;
}

void AFPSDungeonGenerator::SpawnCharacter()
{
	if (Rooms.Num() == 0) return;
	ACharacter* PlayerChar = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (PlayerChar)
	{
		FVector PlayerLoc = ToWorld(Rooms[0].Center()) + FVector(0, 0, 100.f);
		PlayerChar->SetActorLocation(PlayerLoc);
		PlayerChar->SetActorRotation(FRotator::ZeroRotator);

		SpawnShop();
	}
}

void AFPSDungeonGenerator::SpawnEnemyVolumes()
{
	if (!EnemySpawnVolumeClass) return;

	AFPSGameState* GameState = GetWorld()->GetGameState<AFPSGameState>();
	float LevelScale = GameState ? GameState->GetLevelScale() : 1.0f;

	for (int32 i = 1; i < Rooms.Num(); i++)
	{
		const FIntRectSimple& Room = Rooms[i];

		FVector RoomMin = ToWorld(FIntPoint(Room.MinX, Room.MinY));
		FVector RoomMax = ToWorld(FIntPoint(Room.MaxX, Room.MaxY));

		FVector RoomCenter = (RoomMin + RoomMax) * 0.5f;
		FVector RoomExtent = (RoomMax - RoomMin) * 0.5f;

		AEnemySpawnVolume* NewVolume = GetWorld()->SpawnActor<AEnemySpawnVolume>(
			EnemySpawnVolumeClass,
			RoomCenter + FVector(0, 0, 50.f),
			FRotator::ZeroRotator
		);

		if (NewVolume && NewVolume->GetSpawningBox())
		{
			NewVolume->SetLevelScale(LevelScale);

			UBoxComponent* Box = NewVolume->GetSpawningBox();
			Box->SetBoxExtent(FVector(RoomExtent.X, RoomExtent.Y, 100.f));
			Box->SetWorldLocation(RoomCenter + FVector(0, 0, 50.f));
			Box->UpdateBounds();

			NewVolume->SpawnEnemiesFromTable();
		}
	}
}

void AFPSDungeonGenerator::SpawnItemVolumes()
{
	if (!ItemSpawnVolumeClass) return;

	AFPSGameState* GameState = GetWorld()->GetGameState<AFPSGameState>();
	float LevelScale = GameState ? GameState->GetLevelScale() : 1.0f;

	for (int32 i = 1; i < Rooms.Num(); i++)
	{
		const FIntRectSimple& Room = Rooms[i];

		FVector RoomMin = ToWorld(FIntPoint(Room.MinX, Room.MinY));
		FVector RoomMax = ToWorld(FIntPoint(Room.MaxX, Room.MaxY));

		FVector RoomCenter = (RoomMin + RoomMax) * 0.5f;
		FVector RoomExtent = (RoomMax - RoomMin) * 0.5f;

		AItemSpawnVolume* NewVolume = GetWorld()->SpawnActor<AItemSpawnVolume>(
			ItemSpawnVolumeClass,
			RoomCenter + FVector(0, 0, 40.f),
			FRotator::ZeroRotator
		);

		if (NewVolume && NewVolume->GetSpawningBox())
		{
			NewVolume->SetLevelScale(LevelScale);

			UBoxComponent* Box = NewVolume->GetSpawningBox();
			Box->SetBoxExtent(FVector(RoomExtent.X, RoomExtent.Y, 50.f));
			Box->SetWorldLocation(RoomCenter + FVector(0, 0, 40.f));
			Box->UpdateBounds();

			NewVolume->SpawnItemsFromTable();
		}
	}
}


void AFPSDungeonGenerator::SpawnShop()
{
	if (!ShopClass || Rooms.Num() == 0)
		return;

	FIntPoint RoomCenter = Rooms[0].Center();
	FVector RoomWorldLoc = ToWorld(RoomCenter);

	FVector Offset(-300.f, 0.f, -30.f);
	FVector ShopSpawnLoc = RoomWorldLoc + Offset + FVector(0.f, 0.f, 50.f);

	GetWorld()->SpawnActor<AActor>(
		ShopClass,
		ShopSpawnLoc,
		FRotator(0.f, 180.f, 0.f)
	);
}

void AFPSDungeonGenerator::GenerateHallways(FBSPNode* Node)
{
	if (!Node || !Node->Left || !Node->Right)
		return;

	FBSPNode* LeftLeaf = FindLeafWithRoom(Node->Left.Get());
	FBSPNode* RightLeaf = FindLeafWithRoom(Node->Right.Get());
	if (!LeftLeaf || !RightLeaf) return;

	const FIntRectSimple& RoomA = LeftLeaf->Room;
	const FIntRectSimple& RoomB = RightLeaf->Room;

	FIntPoint CenterA = RoomA.Center();
	FIntPoint CenterB = RoomB.Center();
	const int32 HW = HallwayWidth / 2;

	FIntPoint Corner;
	if (FMath::RandBool())
	{
		Corner = FIntPoint(CenterB.X, CenterA.Y);
	}
	else
	{
		Corner = FIntPoint(CenterA.X, CenterB.Y);
	}

	if (CenterA.X != Corner.X)
	{
		FIntRectSimple HallX(
			FMath::Min(CenterA.X, Corner.X),
			CenterA.Y - HW,
			FMath::Max(CenterA.X, Corner.X),
			CenterA.Y + HW
		);
		HallwayRects.Add(FHallwaySeg(HallX));
	}
	else if (CenterA.Y != Corner.Y)
	{
		FIntRectSimple HallY(
			CenterA.X - HW,
			FMath::Min(CenterA.Y, Corner.Y),
			CenterA.X + HW,
			FMath::Max(CenterA.Y, Corner.Y)
		);
		HallwayRects.Add(FHallwaySeg(HallY));
	}

	if (Corner.X != CenterB.X)
	{
		FIntRectSimple HallX(
			FMath::Min(Corner.X, CenterB.X),
			CenterB.Y - HW,
			FMath::Max(Corner.X, CenterB.X),
			CenterB.Y + HW
		);
		HallwayRects.Add(FHallwaySeg(HallX));
	}
	else if (Corner.Y != CenterB.Y)
	{
		FIntRectSimple HallY(
			CenterB.X - HW,
			FMath::Min(Corner.Y, CenterB.Y),
			CenterB.X + HW,
			FMath::Max(Corner.Y, CenterB.Y)
		);
		HallwayRects.Add(FHallwaySeg(HallY));
	}

	GenerateHallways(Node->Left.Get());
	GenerateHallways(Node->Right.Get());
}


void AFPSDungeonGenerator::SpawnAll()
{
	for (const auto& R : Rooms) BuildRoom(R);
	for (const auto& H : HallwayRects) BuildHallRect(H);

	GenerateWallsSeparated();
	GenerateDoors();

	SpawnCharacter();
	SpawnEnemyVolumes();
	SpawnItemVolumes();
}

void AFPSDungeonGenerator::BuildRoom(const FIntRectSimple& R)
{
	const float TileSize = FloorSize.X;
	for (float x = R.MinX; x < R.MaxX; x += TileSize)
	{
		for (float y = R.MinY; y < R.MaxY; y += TileSize)
		{
			FVector Pos = ToWorld(FIntPoint(x, y));
			GetWorld()->SpawnActor<AActor>(FloorClass, Pos, FRotator::ZeroRotator);
			RoomTiles.Add(FIntPoint(x, y));
		}
	}
}

void AFPSDungeonGenerator::BuildHallRect(const FHallwaySeg& H)
{
	const float TileX = FloorSize.X, TileY = FloorSize.Y;
	for (float X = H.Rect.MinX; X < H.Rect.MaxX; X += TileX)
	{
		for (float Y = H.Rect.MinY; Y < H.Rect.MaxY; Y += TileY)
		{
			FVector Loc = ToWorld(FIntPoint(X, Y));
			GetWorld()->SpawnActor<AActor>(FloorClass, Loc, FRotator::ZeroRotator);
			HallTiles.Add(FIntPoint(X, Y));
		}
	}
}

void AFPSDungeonGenerator::GenerateWallsSeparated()
{
	GenerateWallsFromTiles(RoomTiles, HallTiles, WallClass);
	GenerateWallsFromTiles(HallTiles, RoomTiles, HallWallClass);
}


void AFPSDungeonGenerator::GenerateWallsFromTiles(
	const TSet<FIntPoint>& MainTiles,
	const TSet<FIntPoint>& NeighborTiles,
	TSubclassOf<AActor> WallType)
{
	if (MainTiles.Num() == 0 || !WallType) return;

	const bool bIsHall = (WallType == HallWallClass);

	const float TileX = bIsHall ? FMath::Min(FloorSize.X, (float)HallwayWidth) : FloorSize.X;
	const float TileY = bIsHall ? FMath::Min(FloorSize.Y, (float)HallwayWidth) : FloorSize.Y;

	const float WallLength = bIsHall ? HallWallSize.X : WallSize.X;
	const float HalfX = TileX * 0.5f;
	const float HalfY = TileY * 0.5f;
	const float WallHalf = WallLength * 0.5f;
	const float Epsilon = 0.1f;

	TSet<FIntPoint> All = MainTiles.Union(NeighborTiles);
	TSet<FVector> PlacedWalls;

	for (const FIntPoint& Tile : MainTiles)
	{
		struct FDir { int X; int Y; FRotator Rot; FVector Forward; };
		TArray<FDir> Dirs = {
			{ 1, 0, FRotator(0, 0, 0), FVector(1, 0, 0) },
			{ -1, 0, FRotator(0, 180, 0), FVector(-1, 0, 0) },
			{ 0, 1, FRotator(0, 90, 0), FVector(0, 1, 0) },
			{ 0, -1, FRotator(0, 270, 0), FVector(0, -1, 0) }
		};

		for (auto Dir : Dirs)
		{
			bool bHasNeighbor = false;

			for (const FIntPoint& Other : All)
			{
				float DistX = FMath::Abs(Other.X - (Tile.X + Dir.X * TileX));
				float DistY = FMath::Abs(Other.Y - (Tile.Y + Dir.Y * TileY));

				if (DistX <= TileX * 0.5f + Epsilon && DistY <= TileY * 0.5f + Epsilon)
				{
					bHasNeighbor = true;
					break;
				}
			}

			if (!bHasNeighbor)
			{
				FVector Offset(Dir.X * (HalfX + WallHalf), Dir.Y * (HalfY + WallHalf), 0.f);
				FVector WallCenter = ToWorld(Tile) + Offset;

				float TileLength = (FMath::Abs(Dir.X) > 0) ? TileX : TileY;
				float ScaleRatio = TileLength / WallLength;

				AActor* WallActor = GetWorld()->SpawnActor<AActor>(WallType, WallCenter, Dir.Rot);
				if (WallActor)
				{
					WallActor->SetActorScale3D(FVector(ScaleRatio, 1.0f, 1.0f));
					PlacedWalls.Add(WallCenter);
				}
			}
		}
	}
}

void AFPSDungeonGenerator::GenerateDoors()
{
	if (!DoorClass) return;

	const float TileX = FloorSize.X;
	const float TileY = FloorSize.Y;
	const float WallHalf = WallSize.Y * 0.5f;
	const float ZOffset = 0.f;

	TSet<FVector> PlacedDoors;

	for (const FIntRectSimple& Room : Rooms)
	{
		TArray<FIntPoint> EdgeTiles;
		for (int32 X = Room.MinX; X < Room.MaxX; X += TileX)
		{
			EdgeTiles.Add(FIntPoint(X, Room.MinY));
			EdgeTiles.Add(FIntPoint(X, Room.MaxY));
		}
		for (int32 Y = Room.MinY; Y < Room.MaxY; Y += TileY)
		{
			EdgeTiles.Add(FIntPoint(Room.MinX, Y));
			EdgeTiles.Add(FIntPoint(Room.MaxX, Y));
		}

		TArray<FIntPoint> AdjacentHallTiles;

		for (const FIntPoint& Tile : EdgeTiles)
		{
			for (const FIntPoint& HallTile : HallTiles)
			{
				float Dist = FVector2D(Tile - HallTile).Size();
				if (Dist < TileX * 0.6f)
				{
					AdjacentHallTiles.Add(Tile);
					break;
				}
			}
		}

		if (AdjacentHallTiles.Num() == 0)
			continue;

		FVector2D Sum(0, 0);
		for (const FIntPoint& P : AdjacentHallTiles)
			Sum += FVector2D(P.X, P.Y);

		FVector2D Avg = Sum / AdjacentHallTiles.Num();

		FVector2D Dir(0, 0);
		for (const FIntPoint& HallTile : HallTiles)
		{
			float Dist = FVector2D(HallTile - FIntPoint(Avg.X, Avg.Y)).Size();
			if (Dist < TileX * 2.f)
				Dir += FVector2D(HallTile - FIntPoint(Avg.X, Avg.Y)).GetSafeNormal();
		}
		Dir.Normalize();

		FRotator DoorRot = FRotator::ZeroRotator;
		if (FMath::Abs(Dir.X) > FMath::Abs(Dir.Y))
			DoorRot = (Dir.X > 0) ? FRotator(0, 90, 0) : FRotator(0, 270, 0);
		else
			DoorRot = (Dir.Y > 0) ? FRotator(0, 0, 0) : FRotator(0, 180, 0); 

		FVector DoorLoc = ToWorld(FIntPoint(Avg.X, Avg.Y)) + FVector(Dir.X * WallHalf, Dir.Y * WallHalf, ZOffset);

		if (!PlacedDoors.Contains(DoorLoc))
		{
			GetWorld()->SpawnActor<AActor>(DoorClass, DoorLoc, DoorRot);
			DrawDebugBox(GetWorld(), DoorLoc, FVector(40.f, 10.f, 50.f), FColor::Cyan, false, 10.f, 0, 2.f);
			PlacedDoors.Add(DoorLoc);
		}
	}
}
