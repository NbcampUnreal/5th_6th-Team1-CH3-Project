#pragma once

#include "CoreMinimal.h"
#include "FPSItemBase.h"
#include "IB_Scrap.generated.h"


UCLASS()
class TEAMPROJECT_TEAM_1_API AIB_Scrap : public AFPSItemBase
{
	GENERATED_BODY()
	
public:
	virtual void Interact(AActor* Interactor) override;
};
