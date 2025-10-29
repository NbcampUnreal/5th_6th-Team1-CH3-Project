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
	// Sets default values for this actor's properties
	AWeaponbase();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StartAttack();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StopAttack();

};
