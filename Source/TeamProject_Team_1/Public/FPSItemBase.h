#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FPSItemInterface.h"
#include "FPSItemData.h"
#include "FPSItemBase.generated.h"

class USphereComponent;
class UBillboardComponent;
class UMaterialInterface;
class APlayerCharacter;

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

	UTexture2D* RotatedIcon;

	virtual void BeginPlay() override;

	//에디터에서 데이터 변경시 즉시 확인
	virtual void OnConstruction(const FTransform& Transform) override;

	//beginplay 이전에 데이터 초기화
	virtual void PostInitializeComponents() override;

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

	//캐릭터가 InnerSphere내부로 들어와야지만 상호작용 가능하도록
	bool bPlayerInRange = false;

	//인벤토리에서 아이템 크기
	FIntPoint Dimensions;

	//데이터 테이블과 row name을 한번에 관리
	UPROPERTY(EditAnywhere, Category = "Item Data")
	FDataTableRowHandle ItemDataHandle;

	void LoadItemData();


public:
	// 실제 로드된 데이터
	FFPSItemData ItemData;

	virtual void Interact_Implementation(APlayerCharacter* Player) override;

	FIntPoint GetDimensions() const;

	//아이템 회전
	UTexture2D* GetRotatedIcon();

	bool GetIsRotated();
	bool IsRotated;

	void RotateItem();

	virtual void UseItem(APlayerCharacter* Player);
};
