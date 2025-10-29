// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_OverFireRange.h"
#include "Weapon.h"

UBTTask_OverFireRange::UBTTask_OverFireRange()
{
	NodeName = TEXT("Over Fire Range");
}

EBTNodeResult::Type UBTTask_OverFireRange::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::Failed;
}
