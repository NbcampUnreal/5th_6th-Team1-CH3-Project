#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_CheckPlayerSight.generated.h"


UCLASS()
class TEAMPROJECT_TEAM_1_API UBTService_CheckPlayerSight : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTService_CheckPlayerSight();

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	
};
