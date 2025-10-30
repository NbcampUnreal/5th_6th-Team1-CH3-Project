#include "IB_Healing.h"
#include "PlayerCharacter.h"

void AIB_Healing::UseItem(APlayerCharacter* Player)
{
	if (Player)
	{
		Player->AddHealth(HealAmount);
	}
}
