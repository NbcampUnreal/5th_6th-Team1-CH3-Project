// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Reload.h"
#include "CharacterBase.h"
#include "EnemyAIController.h"
#include "AIController.h"
#include "Weapon.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"


UBTTask_Reload::UBTTask_Reload()
{
	NodeName = TEXT("Enemy Reload");
}

EBTNodeResult::Type UBTTask_Reload::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	ACharacterBase* Enemy = Cast<ACharacterBase>(AIController->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;

	AEnemyAIController* AC = Cast<AEnemyAIController>(AIController);
	if (!AC) return EBTNodeResult::Failed;

	AWeapon* EnemyWeapon = Cast<AWeapon>(Enemy->CurrentWeapon);
	if (!EnemyWeapon) return EBTNodeResult::Failed;

	EnemyWeapon->Reload();

	if (EnemyWeapon->bIsReload)
	{
		TWeakObjectPtr<AWeapon> WeakWeapon = EnemyWeapon;
		TWeakObjectPtr<AEnemyAIController> WeakAC = AC;
		TWeakObjectPtr<UBehaviorTreeComponent> WeakOwnerComp = &OwnerComp;
		UBTTask_Reload* TaskNode = this;

		EnemyWeapon->OnReloadFinishedDelegate.AddLambda([WeakWeapon, WeakAC, WeakOwnerComp,TaskNode]()
		{
				if (!WeakWeapon.IsValid() || !WeakAC.IsValid() || !WeakOwnerComp.IsValid()) return;

				if (UBlackboardComponent* BB = WeakAC->GetBlackboardComp())
				{
					BB->SetValueAsBool(TEXT("AmmoIsOut"), false);
				}

				TaskNode->FinishLatentTask(*WeakOwnerComp, EBTNodeResult::Succeeded);
		});
	}
	
	return EBTNodeResult::InProgress;
}
