// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_OverFireRange.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API UBTTask_OverFireRange : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_OverFireRange();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
