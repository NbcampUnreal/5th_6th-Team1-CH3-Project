#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FPSItemInterface.h"
#include "FPSItemData.h"
#include "FPSItemBase.generated.h"

class USphereComponent;
class UBillboardComponent;

UCLASS()
class TEAMPROJECT_TEAM_1_API AFPSItemBase : public AActor, public IFPSItemInterface
{
	GENERATED_BODY()
	
public:	
	AFPSItemBase();

protected:
	//component
	UPROPERTY(EditAnywhere)
	USceneComponent* Scene;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* Mesh;
	UPROPERTY(EditAnywhere)
	USphereComponent* InnerSphere;
	UPROPERTY(EditAnywhere)
	USphereComponent* OuterSphere;
	UPROPERTY(EditAnywhere)
	UBillboardComponent* OuterIcon;
	UPROPERTY(EditAnywhere)
	UBillboardComponent* InnerIcon;

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOuterSphereOverlapBegin(
		UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex,
		bool bFromSweep, 
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnOuterSphereOverlapEnd(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	UFUNCTION()
	void OnInnerSphereOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnInnerSphereOverlapEnd(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	//아이템 크기
	UPROPERTY(EditAnywhere, Category = "Item Info | Dimensions")
	FIntPoint Dimensions;

	//데이터 테이블
	UPROPERTY(EditAnywhere, Category = "Item Data")
	UDataTable* ItemDataTable;

	// 데이터 테이블에서 불러올 Row 이름
	UPROPERTY(EditAnywhere, Category = "Item Data")
	FName ItemRowName;

	// 실제 로드된 데이터
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item Data")
	FFPSItemData ItemData;

	void LoadItemData();

public:
	virtual void Interact(AActor* Interactor) override;

	FIntPoint GetDimensions() const;

};
