// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_CheckPlayerSight.h"
#include "AssassinAIController.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_CheckPlayerSight::UBTService_CheckPlayerSight()
{
	NodeName = TEXT("Check Player Sight");

	bNotifyTick = true;
	Interval = 1.f;
}

void UBTService_CheckPlayerSight::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	AAssassinAIController* AC = Cast<AAssassinAIController>(OwnerComp.GetAIOwner());
	if (!AC) return;

	bool bIsVisible = AC->IsVisibleToPlayer();

	if (bIsVisible)
	{
		AC->GetBlackboardComp()->SetValueAsBool(TEXT("bShouldFlee"), true);
		return;
	}
	else
	{
		AC->GetBlackboardComp()->SetValueAsBool(TEXT("bShouldFlee"), false);
		return;
	}
}
