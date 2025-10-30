#pragma once

#include "CoreMinimal.h"
#include "FPSItemBase.h"
#include "IB_Healing.generated.h"

class PlayerCharacter;

UCLASS()
class TEAMPROJECT_TEAM_1_API AIB_Healing : public AFPSItemBase
{
	GENERATED_BODY()

public:
	void UseItem(APlayerCharacter* Player) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Heal")
	float HealAmount = 30.f;
	
};
