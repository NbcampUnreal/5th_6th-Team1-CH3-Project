#pragma once

#include "CoreMinimal.h"
#include "PlayerCharacter.h"
#include "UObject/Interface.h"
#include "FPSItemInterface.generated.h"


UINTERFACE(MinimalAPI, BlueprintType)
class UFPSItemInterface : public UInterface
{
	GENERATED_BODY()
};


class TEAMPROJECT_TEAM_1_API IFPSItemInterface
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(APlayerCharacter* Player);
};
