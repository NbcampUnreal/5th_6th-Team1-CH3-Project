// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weaponbase.h"
#include "MeleeWeapon.generated.h"


class UBoxComponent;
class UAnimMontage;

UCLASS()
class TEAMPROJECT_TEAM_1_API AMeleeWeapon : public AWeaponbase
{
	GENERATED_BODY()
	
public:	
	AMeleeWeapon();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	UBoxComponent* AttackBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	UAnimMontage* AttackMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	USceneComponent* RootComp;

public:	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	float Damage = 10.f;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* FirstPersonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* ThirdPersonMesh;

	virtual UStaticMeshComponent* GetWeaponMesh() const { return ThirdPersonMesh; };

	virtual void StartAttack() override;

	virtual void StopAttack() override;

	UFUNCTION()
	void OnAttackOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY()
	TSet<APawn*> AlreadyHitPawn;

	APawn* PlayerPawn;

	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	bool bIsAttack = false;
};
