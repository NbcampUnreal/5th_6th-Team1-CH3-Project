// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Attack.h"
#include "EnemyBase.h"
#include "EnemyAIController.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "CharacterBase.h"
#include "Weapon.h"


UBTTask_Attack::UBTTask_Attack()
{
	NodeName = TEXT("Enemy Attack");
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	ACharacterBase* Enemy = Cast<ACharacterBase>(AIController->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;

	AActor* Target = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject("TargetActor"));

	if (Target)
	{
		FVector ShotDir = (Target->GetActorLocation() - Enemy->GetActorLocation()).GetSafeNormal();
		FRotator LookAtRotation = ShotDir.Rotation();

		Enemy->SetActorRotation(FRotator(0.f, LookAtRotation.Yaw, 0.f));

		if (Enemy->CurrentWeapon)
		{
			
			AWeapon* EnemyWeapon = Cast<AWeapon>(Enemy->CurrentWeapon);
			if (EnemyWeapon)
			{
				if (EnemyWeapon->bIsFire)
				{
					return EBTNodeResult::Succeeded;
				}
				if (EnemyWeapon->CurrentBullet <= 0)
				{
					AEnemyAIController* AC = Cast<AEnemyAIController>(AIController);
					if (AC)
					{
						AC->GetBlackboardComp()->SetValueAsBool(TEXT("AmmoIsOut"), true);
					}
					return EBTNodeResult::Failed;
				}
			}
			Enemy->CurrentWeapon->StartAttack();
			UE_LOG(LogTemp, Error, TEXT("StartAttack"));
			return EBTNodeResult::Succeeded;
		}
	}
	return EBTNodeResult::Failed;
}
