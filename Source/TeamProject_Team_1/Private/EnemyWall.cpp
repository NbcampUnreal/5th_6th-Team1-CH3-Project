// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyWall.h"
#include "EnemyWallAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Weaponbase.h"

AEnemyWall::AEnemyWall()
{
	WalkSpeed = 100.f;
	WalkMultiplyer = 1.5f;

	AIControllerClass = AEnemyWallAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	GetCharacterMovement()->bUseRVOAvoidance = false;
}

void AEnemyWall::BeginPlay()
{
	Super::BeginPlay();

	CurrentWeapon->Range = 200.f;
	CurrentWeapon->Damage = 100.f;
}
