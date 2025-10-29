#pragma once

#include "CoreMinimal.h"
#include "StatusIconType.generated.h"

UENUM(BlueprintType)
enum class EStatusIconType : uint8
{
	Tired,
	SpeedDown,
	SpeedUp,
	OverWeight,
	StaminaUp
};
