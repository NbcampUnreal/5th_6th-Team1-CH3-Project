#include "EnemyZombie.h"
#include "EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionTypes.h"

AEnemyZombie::AEnemyZombie()
{
	HP = 300.f;

	WalkSpeed = 50.f;
	WalkMultiplyer = 1.5f;

	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	ThirdPersonWeaponSocket = FName("WeaponSocket");

	DamageMultipliers["head"] = 5.0f;
}

void AEnemyZombie::BeginPlay()
{
	Super::BeginPlay();
}
