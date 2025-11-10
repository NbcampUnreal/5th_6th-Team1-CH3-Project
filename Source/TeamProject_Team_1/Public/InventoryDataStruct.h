#pragma once

#include "CoreMinimal.h"
#include "InventoryDataStruct.generated.h"

USTRUCT()
struct FLines {

	GENERATED_BODY();

	FLines(){};

	TArray<FVector2D> XLines;
	TArray<FVector2D> YLines;
};

USTRUCT()
struct FMousePositionInTile {

	GENERATED_BODY();

	FMousePositionInTile() {};

	bool Right;
	bool Down;
};


USTRUCT(BlueprintType)
struct FInventoryData
{
    GENERATED_BODY()

};
