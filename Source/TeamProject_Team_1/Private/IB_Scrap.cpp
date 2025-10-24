#include "IB_Scrap.h"
#include "InventoryComponent.h"
#include "PlayerCharacter.h"

void AIB_Scrap::Interact_Implementation(APlayerCharacter* Player)
{
    if (Player && Player->InventoryComponent)
    {
        if (Player->InventoryComponent->TryAddItem(this))
        {
            Destroy();
        }
    }
}
