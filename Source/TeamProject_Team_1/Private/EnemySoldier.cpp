// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySoldier.h"
#include "EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionTypes.h"

AEnemySoldier::AEnemySoldier()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;


}

void AEnemySoldier::Attack()
{
}

void AEnemySoldier::Move()
{
}

void AEnemySoldier::TakeDamage(float damage)
{
}

void AEnemySoldier::BeginPlay()
{
	Super::BeginPlay();
	
	UE_LOG(LogTemp, Warning, TEXT("AI Character Spawn"));
}

