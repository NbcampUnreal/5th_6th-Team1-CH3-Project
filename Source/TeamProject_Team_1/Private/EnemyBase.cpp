#include "EnemyBase.h"
#include "PlayerCharacter.h"
#include "FPSPlayerController.h"
#include "FPSHUD.h"
#include "EnemyAIController.h"
#include "Engine/OverlapResult.h"
#include "CollisionQueryParams.h"
#include "TimerManager.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionSystem.h"
#include "Perception/AISense_Damage.h"
#include "Weaponbase.h"
#include "GameFramework/CharacterMovementComponent.h"



AEnemyBase::AEnemyBase()
{
	WalkSpeed = 300.f;
	HP = 100;

    GetCharacterMovement()->bUseRVOAvoidance = true;
    GetCharacterMovement()->AvoidanceConsiderationRadius = 200.f;//감지범위
    GetCharacterMovement()->AvoidanceWeight = 0.2f;//강도
    GetCharacterMovement()->SetRVOAvoidanceWeight(0.2f);

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AEnemyBase::Die()
{
    CurrentWeapon->Destroy();
    Destroy();
}

float AEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	APawn* AttackerPawn = EventInstigator ? EventInstigator->GetPawn() : nullptr;

	if (AttackerPawn)
	{
		APlayerCharacter* AttackingPlayer = Cast<APlayerCharacter>(AttackerPawn);

		if (AttackingPlayer && AttackingPlayer->PlayerControllerRef->HUDWidgetRef)
		{
			AttackingPlayer->PlayerControllerRef->HUDWidgetRef->PlayHitAnimation();
		}
	}

	if (HP <= 0.f)
	{
		if (AttackerPawn)
		{
			APlayerCharacter* AttackingPlayer = Cast<APlayerCharacter>(AttackerPawn);

			if (AttackingPlayer && AttackingPlayer->PlayerControllerRef->HUDWidgetRef)
			{
				AttackingPlayer->PlayerControllerRef->HUDWidgetRef->PlayKillAnimation();
			}
		}
	}

    UAISense_Damage::ReportDamageEvent(
        GetWorld(), 
        this,
        AttackerPawn,
        DamageAmount,
        DamageCauser->GetActorLocation(),
        GetActorLocation()
    );

	return ActualDamage;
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

void AEnemyBase::SetAlerted(bool IsAlerted)
{
    bIsAlerted = IsAlerted;

    if (bIsAlerted)
    {
        GetWorldTimerManager().ClearTimer(ClearAlertTimer);
    }
    AEnemyAIController* AC = Cast<AEnemyAIController>(GetController());
    if (!AC) return;
    UBlackboardComponent* BB = AC->GetBlackboardComp();
    BB->SetValueAsBool(TEXT("bIsAlerted"), IsAlerted);
}

void AEnemyBase::SetClearAlert()
{
    TWeakObjectPtr<AEnemyBase> WeakPtr(this);
    
    GetWorldTimerManager().SetTimer(
        ClearAlertTimer,
        [WeakPtr]()
        {
            if (WeakPtr.IsValid())
            {
                WeakPtr->SetAlerted(false);
            }
        },
        ClearTime,
        false
    );
}


