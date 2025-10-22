// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"
#include "NavigationSystem.h"
#include "TimerManager.h"

AEnemyAIController::AEnemyAIController()
{

}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (InPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s"), *InPawn->GetName());
	}
}

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(
		RandomMoveTimer,
		this,
		&AEnemyAIController::MoveToRandomLocation,
		3.0f,
		true,
		1.0f
	);
}

void AEnemyAIController::MoveToRandomLocation()
{
	APawn* EnemyPawn = GetPawn();
	if (!EnemyPawn) return;

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSystem) return;

	FNavLocation RandomLocation;

	bool bFoundLocation = NavSystem->GetRandomReachablePointInRadius(
		EnemyPawn->GetActorLocation(),
		MoveRadius,
		RandomLocation
	);

	if (bFoundLocation)
	{
		MoveToLocation(RandomLocation.Location);
	}
}
