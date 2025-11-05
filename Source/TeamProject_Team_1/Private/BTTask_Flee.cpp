#include "BTTask_Flee.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerCharacter.h"

UBTTask_Flee::UBTTask_Flee()
{
	NodeName = TEXT("Flee");
}

EBTNodeResult::Type UBTTask_Flee::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	APawn* EnemyPawn = AIController->GetPawn();
	if (!EnemyPawn) return EBTNodeResult::Failed;

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSystem) return EBTNodeResult::Failed;

	ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!PlayerCharacter) return EBTNodeResult::Failed;

	FVector PlayerLoc = PlayerCharacter->GetActorLocation();
	FVector EnemyLoc = EnemyPawn->GetActorLocation();

	FVector AwayDir = (EnemyLoc - PlayerLoc).GetSafeNormal();
	FVector TargetLoc = EnemyLoc + (AwayDir * 800.f);

	FNavLocation ResultLocation;
	if (NavSystem->GetRandomPointInNavigableRadius(TargetLoc, 100.f, ResultLocation))
	{
		if (UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent()) 
		{
			BB->SetValueAsVector(LocationKey.SelectedKeyName, ResultLocation.Location);
			return EBTNodeResult::Succeeded;
		}
	}
	return EBTNodeResult::Failed;
}

