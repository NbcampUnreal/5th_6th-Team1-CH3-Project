#pragma once

#include "CoreMinimal.h"
#include "FPSItemData.generated.h"

USTRUCT(BlueprintType)
struct FFPSItemData: public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	FName ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	FText Description;

	// Item icon
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	UTexture2D* Icon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	UStaticMesh* ItemMesh;

	// item size
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info", meta = (ClampMin = "1"))
	FIntPoint Dimensions;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	FName ItemType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	bool bCanUse;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info", meta = (ClampMin = "0.0"))
	float Price;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info", meta = (ClampMin = "0.0"))
	float Weight;
};
