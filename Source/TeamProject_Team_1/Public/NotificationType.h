#pragma once

#include "CoreMinimal.h"
#include "NotificationType.generated.h"


UENUM(BlueprintType)
enum class ENotificationType : uint8
{
	Get,
	Sell,
	Use,
	NoSpace
};
