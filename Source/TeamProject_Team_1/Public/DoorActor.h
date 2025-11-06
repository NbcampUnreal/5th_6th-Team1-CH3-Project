// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DoorActor.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API ADoorActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ADoorActor();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Door")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, Category = "Door")
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* TriggerBox;

	bool bIsOpen;

	UPROPERTY(EditAnywhere, Category = "Door Settings")
	float OpenAngle = 90.f;

	UPROPERTY(EditAnywhere, Category = "Door Settings")
	float OpenSpeed = 2.f;

	UPROPERTY(EditAnywhere, Category = "Door Settings")
	float CloseDelay = 3.f;

	FTimerHandle CloseTimerHandle;
	FRotator ClosedRotation;
	FRotator TargetRotation;

	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, class UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(class UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, class UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

public:
	virtual void Tick(float DeltaTime) override;

private:
	void OpenDoor();
	void CloseDoor();
};
