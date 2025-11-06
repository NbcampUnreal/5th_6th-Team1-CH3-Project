#pragma once

#include "CoreMinimal.h"
#include "FPSItemData.h"
#include "UObject/NoExportTypes.h"
#include "InventorySaveItem.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API UInventorySaveItem : public UObject
{
	GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<class AFPSItemBase> ItemClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FFPSItemData ItemData;

    UPROPERTY(BlueprintReadWrite)
    FIntPoint Position;

    UPROPERTY(BlueprintReadWrite)
    bool bIsRotated = false;
	
};
