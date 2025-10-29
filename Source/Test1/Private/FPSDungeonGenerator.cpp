#include "FPSDungeonGenerator.h"
#include "DrawDebugHelpers.h"

struct FBSPLeaf
{
	FIntRectSimple Rect;
	TUniquePtr<FBSPLeaf> L, R;
	FIntRectSimple Room;

	FBSPLeaf(const FIntRectSimple& In) : Rect(In) {}
	bool IsLeaf() const { return !L && !R; }

	bool Split(int32 MinLeaf)
	{
		if (!IsLeaf()) return false;
		const bool bH = FMath::RandBool();
		if (bH)
		{
			const int32 Min = Rect.MinY + MinLeaf;
			const int32 Max = Rect.MaxY - MinLeaf;
			if (Max <= Min) return false;
			const int32 Cut = FMath::RandRange(Min, Max);
			L = MakeUnique<FBSPLeaf>(FIntRectSimple(Rect.MinX, Rect.MinY, Rect.MaxX, Cut));
			R = MakeUnique<FBSPLeaf>(FIntRectSimple(Rect.MinX, Cut, Rect.MaxX, Rect.MaxY));
		}
		else
		{
			const int32 Min = Rect.MinX + MinLeaf;
			const int32 Max = Rect.MaxX - MinLeaf;
			if (Max <= Min) return false;
			const int32 Cut = FMath::RandRange(Min, Max);
			L = MakeUnique<FBSPLeaf>(FIntRectSimple(Rect.MinX, Rect.MinY, Cut, Rect.MaxY));
			R = MakeUnique<FBSPLeaf>(FIntRectSimple(Cut, Rect.MinY, Rect.MaxX, Rect.MaxY));
		}
		return true;
	}

	void CreateRooms(TArray<FIntRectSimple>& OutRooms, int32 RoomPadding)
	{
		if (!IsLeaf()) { if (L) L->CreateRooms(OutRooms, RoomPadding); if (R) R->CreateRooms(OutRooms, RoomPadding); return; }

		const int32 W = Rect.Width(), H = Rect.Height();
		const int32 MaxW = FMath::Max(1, W - RoomPadding * 2);
		const int32 MaxH = FMath::Max(1, H - RoomPadding * 2);
		const int32 RW = FMath::RandRange(FMath::Max(600, MaxW * 2 / 3), MaxW);
		const int32 RH = FMath::RandRange(FMath::Max(600, MaxH * 2 / 3), MaxH);
		const int32 RX = FMath::RandRange(Rect.MinX + RoomPadding, Rect.MaxX - RoomPadding - RW);
		const int32 RY = FMath::RandRange(Rect.MinY + RoomPadding, Rect.MaxY - RoomPadding - RH);

		Room = FIntRectSimple(RX, RY, RX + RW, RY + RH);
		OutRooms.Add(Room);
	}

	static void Gather(const FBSPLeaf* N, TArray<const FBSPLeaf*>& Out)
	{
		if (!N) return;
		if (N->IsLeaf()) { Out.Add(N); return; }
		Gather(N->L.Get(), Out);
		Gather(N->R.Get(), Out);
	}
};

AFPSDungeonGenerator::AFPSDungeonGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AFPSDungeonGenerator::BeginPlay()
{
	Super::BeginPlay();
	GenerateDungeonBSP();
	GenerateHallwaysBetweenRooms();
	SpawnAll();
}


void AFPSDungeonGenerator::GenerateDungeonBSP()
{
	Rooms.Reset();
	HallwayRects.Reset();

	const int32 HW = MapWidth / 2, HH = MapHeight / 2;
	TUniquePtr<FBSPLeaf> Root = MakeUnique<FBSPLeaf>(FIntRectSimple(-HW, -HH, +HW, +HH));

	TArray<FBSPLeaf*> leaves; leaves.Add(Root.Get());
	bool split = true; int guard = 0;
	while (split && guard++ < 256)
	{
		split = false;
		auto snap = leaves;
		for (FBSPLeaf* lf : snap)
		{
			if (!lf->IsLeaf()) continue;
			const int32 W = lf->Rect.Width(), H = lf->Rect.Height();
			const bool can = (W >= MinLeafSize * 2) || (H >= MinLeafSize * 2) || (W >= MinLeafSize * 3 / 2 && H >= MinLeafSize * 3 / 2);
			if (!can) continue;
			if (lf->Split(MinLeafSize))
			{
				leaves.Remove(lf);
				leaves.Add(lf->L.Get()); leaves.Add(lf->R.Get());
				split = true;
			}
		}
	}

	Root->CreateRooms(Rooms, RoomPadding);
}

void AFPSDungeonGenerator::GenerateHallwaysBetweenRooms()
{

	if (Rooms.Num() <= 1) return;

	TArray<int32> attached; attached.Add(0);
	TArray<int32> pool; for (int32 i = 1; i < Rooms.Num(); ++i) pool.Add(i);

	auto Dist2 = [&](int32 A, int32 B)
		{
			const FVector2D a(Rooms[A].Center()); const FVector2D b(Rooms[B].Center());
			return (a - b).SizeSquared();
		};

	while (pool.Num() > 0)
	{
		int32 bestA = -1, bestB = -1; float best = FLT_MAX;
		for (int32 a : attached)
			for (int32 b : pool)
			{
				const float d = Dist2(a, b);
				if (d < best) { best = d; bestA = a; bestB = b; }
			}

		const FIntPoint P0 = ClosestPerimeterPoint(Rooms[bestA], Rooms[bestB]);
		const FIntPoint P1 = ClosestPerimeterPoint(Rooms[bestB], Rooms[bestA]);

		const int32 hw = HallwayWidth / 2;

		if (P0.X == P1.X || P0.Y == P1.Y)
		{
			if (P0.X == P1.X)
			{
				const int32 x0 = P0.X - hw, x1 = P0.X + hw;
				const int32 y0 = FMath::Min(P0.Y, P1.Y), y1 = FMath::Max(P0.Y, P1.Y);
				HallwayRects.Add(FHallwaySeg(FIntRectSimple(x0, y0, x1, y1)));
			}
			else
			{
				const int32 y0 = P0.Y - hw, y1 = P0.Y + hw;
				const int32 x0 = FMath::Min(P0.X, P1.X), x1 = FMath::Max(P0.X, P1.X);
				HallwayRects.Add(FHallwaySeg(FIntRectSimple(x0, y0, x1, y1)));
			}
		}
		else
		{
			if (FMath::RandBool())
			{
				{
					const int32 x0 = P0.X - hw, x1 = P0.X + hw;
					const int32 y0 = FMath::Min(P0.Y, P1.Y), y1 = FMath::Max(P0.Y, P1.Y);
					HallwayRects.Add(FHallwaySeg(FIntRectSimple(x0, y0, x1, y1)));
				}
				{
					const int32 y0 = P1.Y - hw, y1 = P1.Y + hw;
					const int32 x0 = FMath::Min(P0.X, P1.X), x1 = FMath::Max(P0.X, P1.X);
					HallwayRects.Add(FHallwaySeg(FIntRectSimple(x0, y0, x1, y1)));
				}
			}
			else
			{
				{
					const int32 y0 = P0.Y - hw, y1 = P0.Y + hw;
					const int32 x0 = FMath::Min(P0.X, P1.X), x1 = FMath::Max(P0.X, P1.X);
					HallwayRects.Add(FHallwaySeg(FIntRectSimple(x0, y0, x1, y1)));
				}
				{
					const int32 x0 = P1.X - hw, x1 = P1.X + hw;
					const int32 y0 = FMath::Min(P0.Y, P1.Y), y1 = FMath::Max(P0.Y, P1.Y);
					HallwayRects.Add(FHallwaySeg(FIntRectSimple(x0, y0, x1, y1)));
				}
			}
		}

		attached.Add(bestB);
		pool.Remove(bestB);
	}
}

FIntPoint AFPSDungeonGenerator::ClosestPerimeterPoint(const FIntRectSimple& A, const FIntRectSimple& B) const
{
	const FIntPoint CA = A.Center();
	const FIntPoint CB = B.Center();

	if (FMath::Abs(CB.X - CA.X) > FMath::Abs(CB.Y - CA.Y))
	{
		if (CB.X >= CA.X) return FIntPoint(A.MaxX, FMath::Clamp(CB.Y, A.MinY, A.MaxY));
		else             return FIntPoint(A.MinX, FMath::Clamp(CB.Y, A.MinY, A.MaxY));
	}
	else
	{
		if (CB.Y >= CA.Y) return FIntPoint(FMath::Clamp(CB.X, A.MinX, A.MaxX), A.MaxY);
		else             return FIntPoint(FMath::Clamp(CB.X, A.MinX, A.MaxX), A.MinY);
	}
}


void AFPSDungeonGenerator::SpawnAll()
{
	for (const FIntRectSimple& R : Rooms)
	{
		BuildRoom(R);
	}

	for (const FHallwaySeg& H : HallwayRects)
	{
		BuildHallRect(H);
	}
}

void AFPSDungeonGenerator::BuildRoom(const FIntRectSimple& R)
{
	if (RoomWallClass && RoomWallUnit > 1.f)
		BuildRectWalls(R, RoomWallClass, RoomWallUnit, RoomWallZ);

	TileFloorInRect(R);
}

void AFPSDungeonGenerator::BuildHallRect(const FHallwaySeg& H)
{
	TileFloorInRect(H.Rect);

	if (!HallSideWallClass || HallSideUnit <= 1.f) return;

	const FIntRectSimple& R = H.Rect;
	const FVector A = ToWorld(FIntPoint(R.MinX, R.MinY));
	const FVector B = ToWorld(FIntPoint(R.MaxX, R.MinY));
	const FVector C = ToWorld(FIntPoint(R.MaxX, R.MaxY));
	const FVector D = ToWorld(FIntPoint(R.MinX, R.MaxY));

	const float LenX = FVector::Dist2D(A, B);
	const float LenY = FVector::Dist2D(B, C);
	if (LenX >= LenY)
	{
		TileWallAlongLine(HallSideWallClass, A, B, HallSideUnit, 0.f, HallSideZ);  
		TileWallAlongLine(HallSideWallClass, D, C, HallSideUnit, 0.f, HallSideZ);   
	}
	else
	{
		TileWallAlongLine(HallSideWallClass, B, C, HallSideUnit, 90.f, HallSideZ);   
		TileWallAlongLine(HallSideWallClass, A, D, HallSideUnit, 90.f, HallSideZ);  
	}
}

void AFPSDungeonGenerator::BuildRectWalls(const FIntRectSimple& R, TSubclassOf<AActor> WallClass, float UnitLen, float ZOfs)
{
	const FVector A = ToWorld({ R.MinX, R.MinY }) + FVector(0, 0, ZOfs);
	const FVector B = ToWorld({ R.MaxX, R.MinY }) + FVector(0, 0, ZOfs);
	const FVector C = ToWorld({ R.MaxX, R.MaxY }) + FVector(0, 0, ZOfs);
	const FVector D = ToWorld({ R.MinX, R.MaxY }) + FVector(0, 0, ZOfs);

	TileWallAlongLine(WallClass, A, B, UnitLen, 0.f, ZOfs);
	TileWallAlongLine(WallClass, B, C, UnitLen, 90.f, ZOfs);
	TileWallAlongLine(WallClass, C, D, UnitLen, 180.f, ZOfs);
	TileWallAlongLine(WallClass, D, A, UnitLen, 90.f, ZOfs);
}

void AFPSDungeonGenerator::TileWallAlongLine(TSubclassOf<AActor> WallClass, const FVector& A, const FVector& B, float UnitLen, float YawDeg, float ZOfs)
{
	if (!*WallClass || UnitLen <= 1.f) return;

	const float Dist = FVector::Dist2D(A, B);
	if (Dist < UnitLen * 0.5f) return;

	const int32 Count = FMath::CeilToInt(Dist / UnitLen);
	const FVector Dir = (B - A).GetSafeNormal2D();

	for (int32 i = 0; i < Count; ++i)
	{
		FVector Loc2D = A + Dir * (UnitLen * i);
		if (i == Count - 1) Loc2D = B - Dir * (UnitLen * 0.5f); 

		const FVector Loc = FVector(Loc2D.X, Loc2D.Y, A.Z); 
		GetWorld()->SpawnActor<AActor>(WallClass, Loc, FRotator(0.f, YawDeg, 0.f));
	}
}

void AFPSDungeonGenerator::TileFloorInRect(const FIntRectSimple& RLocal)
{
	if (!*FloorClass || FloorTileX <= 1.f || FloorTileY <= 1.f) return;

	const int32 CountX = FMath::CeilToInt((RLocal.MaxX - RLocal.MinX) / FloorTileX);
	const int32 CountY = FMath::CeilToInt((RLocal.MaxY - RLocal.MinY) / FloorTileY);

	for (int32 ix = 0; ix < CountX; ++ix)
	{
		float XPos = RLocal.MinX + FloorTileX * (ix + 0.5f);
		if (XPos + FloorTileX * 0.5f > RLocal.MaxX) XPos = RLocal.MaxX - FloorTileX * 0.5f;

		for (int32 iy = 0; iy < CountY; ++iy)
		{
			float YPos = RLocal.MinY + FloorTileY * (iy + 0.5f);
			if (YPos + FloorTileY * 0.5f > RLocal.MaxY) YPos = RLocal.MaxY - FloorTileY * 0.5f;

			const int32 Xi = FMath::RoundToInt(XPos);
			const int32 Yi = FMath::RoundToInt(YPos);
			const FVector Loc = ToWorld({ Xi, Yi }) + FVector(0, 0, FloorZ);
			GetWorld()->SpawnActor<AActor>(FloorClass, Loc, FRotator::ZeroRotator);
		}
	}
}
