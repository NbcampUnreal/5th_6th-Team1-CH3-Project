// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySoldier.h"
#include "EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionTypes.h"
#include "Weapon.h"

AEnemySoldier::AEnemySoldier()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	DamageMultipliers["head"] = 5.0f;
}

void AEnemySoldier::BeginPlay()
{
	Super::BeginPlay();
	AWeapon* WeaponGun = Cast<AWeapon>(CurrentWeapon);
	CurrentWeapon->Damage = CurrentWeapon->Damage / DamageDecrease;
	if (WeaponGun) 
	{
		WeaponGun->RateOfFire = WeaponGun->RateOfFire / FirRateDecrease;
		WeaponGun->TimeBetweensShots = 60.f / WeaponGun->RateOfFire;
	}
}

