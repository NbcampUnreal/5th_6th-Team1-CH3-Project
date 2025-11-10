#pragma once

#include "CoreMinimal.h"
#include "FPSItemBase.h"
#include "IB_Injector.generated.h"

UCLASS()
class TEAMPROJECT_TEAM_1_API AIB_Injector : public AFPSItemBase
{
	GENERATED_BODY()
public:
	void UseItem(APlayerCharacter* Player) override;
	
};
