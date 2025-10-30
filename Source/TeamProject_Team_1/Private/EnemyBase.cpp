// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBase.h"
#include "EnemyAIController.h"
#include "Engine/OverlapResult.h"
#include "CollisionQueryParams.h"


AEnemyBase::AEnemyBase()
{
	WalkSpeed = 300.f;
	HP = 100;
}

void AEnemyBase::AlertNearbyEnemies(AActor* InstigatorActor)
{
    DrawDebugSphere(GetWorld(), GetActorLocation(), AlertRadius, 16, FColor::Red, false, 2.f);
    UWorld* World = GetWorld();
    if (!World) return;

    TArray<FOverlapResult> Overlaps;
    FCollisionObjectQueryParams ObjectParams(ECC_Pawn);
    FCollisionQueryParams QueryParams(NAME_None, false, this);
    FCollisionShape Sphere = FCollisionShape::MakeSphere(AlertRadius);

    bool bHit = World->OverlapMultiByObjectType(
        Overlaps,
        GetActorLocation(),
        FQuat::Identity,
        ObjectParams,
        Sphere,
        QueryParams
    );

    if (bHit)
    {
        for (const FOverlapResult& Result : Overlaps)
        {
            AActor* Actor = Result.GetActor();
            if (Actor && Actor != this)
            {
                AEnemyBase* OtherEnemy = Cast<AEnemyBase>(Actor);
                if (!OtherEnemy) return;
                AEnemyAIController* OtherEnemyAC = Cast<AEnemyAIController>(OtherEnemy->GetController());
                if (!OtherEnemyAC) return;
                
                OtherEnemyAC->OnAllyAlerted(InstigatorActor);
            }
        }
    }


}


