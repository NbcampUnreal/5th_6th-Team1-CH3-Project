#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FPSItemInterface.generated.h"


UINTERFACE(MinimalAPI)
class UFPSItemInterface : public UInterface
{
	GENERATED_BODY()
};


class TEAMPROJECT_TEAM_1_API IFPSItemInterface
{
	GENERATED_BODY()

public:
	virtual void Interact(AActor* Interactor) = 0;
};
