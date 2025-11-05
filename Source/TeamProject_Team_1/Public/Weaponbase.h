// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weaponbase.generated.h"

UCLASS(Abstract)
class TEAMPROJECT_TEAM_1_API AWeaponbase : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeaponbase();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float Range = 3000.f;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StartAttack();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StopAttack();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	float GetRange();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Reload();

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Weapon")
	float Damage = 10.f;

	UFUNCTION()
	virtual UMeshComponent* GetWeaponMesh() const PURE_VIRTUAL(AWeaponBase::GetWeaponMesh, return nullptr;);
};
