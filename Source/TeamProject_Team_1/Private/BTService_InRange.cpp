// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_InRange.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Weapon.h"
#include "EnemyBase.h"

UBTService_InRange::UBTService_InRange()
{
	Interval = 0.2f;
}

void UBTService_InRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AC = OwnerComp.GetAIOwner();
	if (!AC) return;
	APawn* Pawn = AC->GetPawn();
	if (!Pawn) return;

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return;

	AActor* Target = Cast<AActor>(BB->GetValueAsObject(TEXT("TargetActor")));
	if (!Target)
	{
		BB->SetValueAsBool(TEXT("IsInAttackRange"), false);
		return;
	}

	FVector PawnLoc = Pawn->GetActorLocation();
	FVector TargetLoc = Target->GetActorLocation();
	float Dist = FVector::Dist(PawnLoc, TargetLoc);
	AEnemyBase* EnemyBase = Cast<AEnemyBase>(Pawn);

	if (!EnemyBase) return;

	if (Dist <= EnemyBase->CurrentWeapon->GetRange())
	{
		BB->SetValueAsBool(TEXT("IsInAttackRange"), true);
	}
	else {
		BB->SetValueAsBool(TEXT("IsInAttackRange"), false);
	}

}
