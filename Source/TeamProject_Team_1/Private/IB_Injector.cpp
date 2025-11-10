#include "IB_Injector.h"
#include "PlayerCharacter.h"

void AIB_Injector::UseItem(APlayerCharacter* Player)
{
	if (Player)
	{
		Player->ApplyInjectorEffect(5.f);
	}
}
