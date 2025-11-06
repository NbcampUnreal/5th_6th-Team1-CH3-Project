#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

class AFPSItemBase;
class UInventoryGridWidget;
class UInventoryWidget;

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
	UPROPERTY(EditAnywhere, Category = "Inventory Size")
	float MaxWeight = 5.f;
	float CurrentWeight = 0.f;

	//item data
	UPROPERTY()
	TArray<AFPSItemBase*> Items;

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
	UInventoryWidget* InventoryWidgetRef;

	TMap<AFPSItemBase*, FIntPoint> GetAllItems();

	void SetInventoryGridWidget(UInventoryGridWidget* GridWidget);
	void SetInventoryWidget(UInventoryWidget* InventoryWidget);

	void IncreaseWeight(float ItemWeight);
	void DecreaseWeight(float ItemWeight);

	void RemoveItem(AFPSItemBase* ItemToRemove);

	void RefreshAllItems();

	void SaveInventory();
	void LoadInventory();
protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	TMap<AFPSItemBase*, FIntPoint> AllItems;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
