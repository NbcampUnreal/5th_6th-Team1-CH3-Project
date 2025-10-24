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

	// 아이템 아이콘 (UI에서 표시할 썸네일)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	UTexture2D* Icon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	UStaticMesh* ItemMesh;

	// 아이템 크기 (인벤토리용)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	FIntPoint Dimensions;

	// 아이템 유형 (예: 소비, 무기, 재료 등)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	FName ItemType;

	//사용 가능한 아이템인지
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
	bool bCanUse;
};
