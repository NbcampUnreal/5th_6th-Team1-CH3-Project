
#include "FPSDungeonGenerator.h"  
#include "Kismet/GameplayStatics.h"


AFPSDungeonGenerator::AFPSDungeonGenerator()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AFPSDungeonGenerator::BeginPlay()
{
	Super::BeginPlay();
	GenerateDungeon();
	
}

void AFPSDungeonGenerator::GenerateDungeon()
{
    FVector2D CurrentPos(0, 0);

    FDungeonRoom StartRoom;
    StartRoom.GridPos = CurrentPos;
    RoomMap.Add(CurrentPos, StartRoom);

    for (int i = 0; i < TargetRoomCount - 1; i++)
    {
        TArray<FVector2D> Directions = {
            FVector2D(1, 0), FVector2D(-1, 0),
            FVector2D(0, 1), FVector2D(0, -1)
        };

        FVector2D NewPos;
        int Attempts = 0;

        do
        {
            FVector2D Dir = Directions[FMath::RandRange(0, Directions.Num() - 1)];
            NewPos = CurrentPos + Dir;
            Attempts++;
        } while (RoomMap.Contains(NewPos) && Attempts < 10);

        if (RoomMap.Contains(NewPos))
        {
            TArray<FVector2D> Keys;
            RoomMap.GetKeys(Keys);
            CurrentPos = Keys[FMath::RandRange(0, Keys.Num() - 1)];
            continue;
        }

        FDungeonRoom NewRoom;
        NewRoom.GridPos = NewPos;
        RoomMap.Add(NewPos, NewRoom);

        RoomMap[CurrentPos].ConnectedRooms.Add(NewPos);
        RoomMap[NewPos].ConnectedRooms.Add(CurrentPos);

        CurrentPos = NewPos;
    }

    for (auto& Pair : RoomMap)
    {
        FVector SpawnLoc(Pair.Key.X * RoomSpacing, Pair.Key.Y * RoomSpacing, 0);
        GetWorld()->SpawnActor<AActor>(RoomClass, SpawnLoc, FRotator::ZeroRotator);
    }

    UE_LOG(LogTemp, Log, TEXT("던전 생성 완료! 방 개수: %d"), RoomMap.Num());
}

