#include "EnemyAssassin.h"
#include "AssassinAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionTypes.h"
#include "Weaponbase.h"

AEnemyAssassin::AEnemyAssassin()
{
	WalkSpeed = 400.f;
	WalkMultiplyer = 2.f;

	AIControllerClass = AAssassinAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

}

void AEnemyAssassin::BeginPlay()
{
	Super::BeginPlay();

	if (CurrentWeapon)
	{
		CurrentWeapon->Damage = 100.f;
	}
}
