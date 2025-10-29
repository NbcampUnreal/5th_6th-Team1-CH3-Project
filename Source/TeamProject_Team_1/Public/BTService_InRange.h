
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_InRange.generated.h"

class AAIController;

UCLASS()
class TEAMPROJECT_TEAM_1_API UBTService_InRange : public UBTService
{
	GENERATED_BODY()
public:
	UBTService_InRange();
protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
