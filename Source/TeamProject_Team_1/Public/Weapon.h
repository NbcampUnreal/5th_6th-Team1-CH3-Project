// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class USkeletalMeshComponent;
class APlayerController;

UCLASS()
class TEAMPROJECT_TEAM_1_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeapon();

protected:
	virtual void BeginPlay() override;

	virtual void Tick(float deltatime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* FirstPersonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* ThirdPersonMesh;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float RateOfFire = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float Damage = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float Range = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float SpreadDegrees = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TSubclassOf<UDamageType> DamageType;

	FTimerHandle TimerHandle_TimeBetweenShots;
	float TimeBetweensShots = 60.f / RateOfFire;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Effects")
	UParticleSystem* ImpactEffect;

	int32 ContinuousShotCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	float RecoilPitch = 1.5f;
	float CurrentRecoilPitch = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	float RecoilYawMax = 0.3f;
	float CurrentRecoilYaw = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	FRotator CurrentRot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	FRotator TargetRot;

	

	APawn* OwnerPawn;
	APlayerController* PC;
	float InterpSpeed = 30.f;

public:	

	UFUNCTION(BlueprintPure, Category = "Weapon")
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; };

	UFUNCTION(BlueprintPure, Category = "Weapon")
	USkeletalMeshComponent* GetThirdPersonMesh() const { return ThirdPersonMesh; };

	UFUNCTION(BlueprintCallable, Category ="Weapon")
	void Fire();

	UFUNCTION(BlueprintCallable, Category="Weapon")
	void StartFire();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StopFire();

	UFUNCTION(BlueprintCallable, Category = "Weapon|recoil")
	void Applyrecoil();


};
