#include "EnemyBase.h"
#include "PlayerCharacter.h"
#include "FPSPlayerController.h"
#include "FPSHUD.h"

AEnemyBase::AEnemyBase()
{
	WalkSpeed = 300.f;
	HP = 100;
}

float AEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	HP -= ActualDamage;

	APawn* AttackerPawn = EventInstigator ? EventInstigator->GetPawn() : nullptr;

	if (AttackerPawn)
	{
		APlayerCharacter* AttackingPlayer = Cast<APlayerCharacter>(AttackerPawn);

		if (AttackingPlayer && AttackingPlayer->PlayerControllerRef->HUDWidgetRef)
		{
			AttackingPlayer->PlayerControllerRef->HUDWidgetRef->PlayHitAnimation();
		}
	}

	if (HP <= 0.f)
	{
		if (AttackerPawn)
		{
			APlayerCharacter* AttackingPlayer = Cast<APlayerCharacter>(AttackerPawn);

			if (AttackingPlayer && AttackingPlayer->PlayerControllerRef->HUDWidgetRef)
			{
				AttackingPlayer->PlayerControllerRef->HUDWidgetRef->PlayKillAnimation();
			}
		}
		
		UE_LOG(LogTemp, Error, TEXT("%s is Dead"), *GetName());
		Die();
	}
	
	return ActualDamage;
}



