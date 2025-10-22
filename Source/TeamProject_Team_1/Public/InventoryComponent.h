#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

class AFPSItemBase;
class UInventoryGridWidget;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEAMPROJECT_TEAM_1_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryComponent();

	//inventory size
	UPROPERTY(EditAnywhere, Category = "Inventory Size")
	int32 Colums;
	UPROPERTY(EditAnywhere, Category = "Inventory Size")
	int32 Rows;
	UPROPERTY(EditAnywhere, Category = "Inventory Size")
	float TileSize;

	//item data
	TArray<AFPSItemBase*> Items;
	//캐릭터 beginplay에서 배열 크기 초기화
	//InventoryComponent->Items.SetNum(InventoryComponent->Colums * InventoryComponent->Rows);

	bool TryAddItem(AFPSItemBase* ItemToAdd);
	bool IsRoomAvailable(AFPSItemBase* ItemToAdd, int32 TopLeftIndex);
	bool IsTileValid(FIntPoint Tile);
	bool GetResultAtIndex(int32 Index);

	AFPSItemBase* GetItemAtIndex(int32 Index);
	
	FIntPoint IndexToTile(int32 Index);
	int32 TileToIndex(FIntPoint Tile);

	void AddItemAt(AFPSItemBase* ItemToAdd, int32 TopLeftIndex);

	//item UI
	bool AddedItem = false;

	UInventoryGridWidget* InventoryGridWidgetRef;

	TMap<AFPSItemBase*, FIntPoint> GetAllItems();

	void SetInventoryGridWidget(UInventoryGridWidget* GridWidgetRef);

	void RemoveItem(AFPSItemBase* ItemToRemove);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	TMap<AFPSItemBase*, FIntPoint> AllItems;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
