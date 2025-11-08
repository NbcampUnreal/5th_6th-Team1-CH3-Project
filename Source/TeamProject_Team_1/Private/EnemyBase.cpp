#include "EnemyBase.h"
#include "PlayerCharacter.h"
#include "FPSPlayerController.h"
#include "FPSHUD.h"
#include "EnemyAIController.h"
#include "Engine/OverlapResult.h"
#include "CollisionQueryParams.h"
#include "TimerManager.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionSystem.h"
#include "Perception/AISense_Damage.h"
#include "Weaponbase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DamageEvents.h"


AEnemyBase::AEnemyBase()
{
	WalkSpeed = 300.f;
	HP = 100;

	GetCharacterMovement()->bUseRVOAvoidance = true;
	GetCharacterMovement()->AvoidanceConsiderationRadius = 200.f;
	GetCharacterMovement()->AvoidanceWeight = 0.2f;
	GetCharacterMovement()->SetRVOAvoidanceWeight(0.2f);

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel1,ECollisionResponse::ECR_Ignore);

	DamageMultipliers.Add("head", 2.0f);
	DamageMultipliers.Add("spine_01", 1.0f);  // 몸통
	DamageMultipliers.Add("upperarm_l", 0.7f);
	DamageMultipliers.Add("upperarm_r", 0.7f);
	DamageMultipliers.Add("thigh_l", 0.5f);
	DamageMultipliers.Add("thigh_r", 0.5f);
}

void AEnemyBase::Die()
{
	GetCharacterMovement()->DisableMovement();

	AAIController* AIController = Cast<AAIController>(GetController());
	if (AIController)
	{
		AIController->UnPossess();
		AIController->Destroy();
	}

	CurrentWeapon->StopAttack();

	GetWorldTimerManager().ClearTimer(SoundTimerHandle);

	USkeletalMeshComponent* MeshComp = GetMesh();

	if (MeshComp)
	{
		MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
		MeshComp->bBlendPhysics = true;
		MeshComp->SetSimulatePhysics(true);
		MeshComp->SetAllBodiesSimulatePhysics(true);
		MeshComp->WakeAllRigidBodies();
	}
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	GetWorldTimerManager().SetTimer(
		DeadTimer,
		this,
		&AEnemyBase::DestroyEnemy,
		DestroyInterval,
		false
	);
}

float AEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	APawn* AttackerPawn = EventInstigator ? EventInstigator->GetPawn() : nullptr;

	if (AttackerPawn)
	{
		APlayerCharacter* AttackingPlayer = Cast<APlayerCharacter>(AttackerPawn);

		if (AttackingPlayer && AttackingPlayer->PlayerControllerRef->HUDWidgetRef)
		{
			AttackingPlayer->PlayerControllerRef->HUDWidgetRef->PlayHitAnimation();
		}
	}

	const FPointDamageEvent* PointEvent = (const FPointDamageEvent*)&DamageEvent;
	if (PointEvent && PointEvent->HitInfo.BoneName != NAME_None)
	{
		float Multiplier = GetDamageMultiplier(PointEvent->HitInfo.BoneName);
		ActualDamage *= Multiplier;
		UE_LOG(LogTemp, Error, TEXT("Bone Name = %s , Damage = %.2f"), *PointEvent->HitInfo.BoneName.ToString(), ActualDamage);
	}

	HP -= ActualDamage;

	if (HP <= 0.f)
	{
		Die();
		if (!IsDead&&AttackerPawn)
		{
			IsDead = true;
			APlayerCharacter* AttackingPlayer = Cast<APlayerCharacter>(AttackerPawn);

			if (AttackingPlayer && AttackingPlayer->PlayerControllerRef->HUDWidgetRef)
			{
				AttackingPlayer->PlayerControllerRef->HUDWidgetRef->PlayKillAnimation();
			}
		}
	}

	UAISense_Damage::ReportDamageEvent(
		GetWorld(),
		this,
		AttackerPawn,
		DamageAmount,
		DamageCauser->GetActorLocation(),
		GetActorLocation()
	);

	return ActualDamage;
}

void AEnemyBase::DestroyEnemy()
{
	CurrentWeapon->Destroy();
	Destroy();
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(
		SoundTimerHandle,
		this,
		&AEnemyBase::PlayVoiceSound,
		SoundInterval+FMath::RandRange(0.f,5.f),
		true,
		1.0f
	);
}

void AEnemyBase::PlayVoiceSound()
{
	if (MonsterSound && GetMesh())
	{
		UAudioComponent* AudioComp = UGameplayStatics::SpawnSoundAttached(
			MonsterSound, 
			GetMesh(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::KeepRelativeOffset,
			true,
			1.f,
			1.f,
			0.f,
			AttenuationSettings
		);
	}
}

float AEnemyBase::GetDamageMultiplier(const FName& BoneName) const
{
	USkeletalMeshComponent* MeshComp = GetMesh();
	if (!MeshComp) return 1.0f;

	int32 BoneIndex = MeshComp->GetBoneIndex(BoneName);
	if (BoneIndex == INDEX_NONE) return 1.0f;
	
	while (BoneIndex != INDEX_NONE)
	{
		FName CurrentBone = MeshComp->GetBoneName(BoneIndex);

		FString Bonestr = CurrentBone.ToString().ToLower();

		for (const auto& Pair : DamageMultipliers)
		{
			if (Bonestr.Contains(Pair.Key))
				return Pair.Value;
		}

		BoneIndex = MeshComp->GetBoneIndex(MeshComp->GetParentBone(CurrentBone));
	}
	return 1.0f;
}

void AEnemyBase::AlertNearbyEnemies(AActor* InstigatorActor)
{
	//DrawDebugSphere(GetWorld(), GetActorLocation(), AlertRadius, 16, FColor::Red, false, 2.f);
	UWorld* World = GetWorld();
	if (!World) return;

	TArray<FOverlapResult> Overlaps;
	FCollisionObjectQueryParams ObjectParams(ECC_Pawn);
	FCollisionQueryParams QueryParams(NAME_None, false, this);
	FCollisionShape Sphere = FCollisionShape::MakeSphere(AlertRadius);

	bool bHit = World->OverlapMultiByObjectType(
		Overlaps,
		GetActorLocation(),
		FQuat::Identity,
		ObjectParams,
		Sphere,
		QueryParams
	);

	if (bHit)
	{
		for (const FOverlapResult& Result : Overlaps)
		{
			AActor* Actor = Result.GetActor();
			if (Actor && Actor != this)
			{
				AEnemyBase* OtherEnemy = Cast<AEnemyBase>(Actor);
				if (!OtherEnemy) return;
				AEnemyAIController* OtherEnemyAC = Cast<AEnemyAIController>(OtherEnemy->GetController());
				if (!OtherEnemyAC) return;

				OtherEnemyAC->OnAllyAlerted(InstigatorActor);
			}
		}
	}
}

void AEnemyBase::SetAlerted(bool IsAlerted)
{
	bIsAlerted = IsAlerted;

	if (bIsAlerted)
	{
		GetWorldTimerManager().ClearTimer(ClearAlertTimer);
	}
	AEnemyAIController* AC = Cast<AEnemyAIController>(GetController());
	if (!AC) return;
	UBlackboardComponent* BB = AC->GetBlackboardComp();
	BB->SetValueAsBool(TEXT("bIsAlerted"), IsAlerted);
}

void AEnemyBase::SetClearAlert()
{
	TWeakObjectPtr<AEnemyBase> WeakPtr(this);

	GetWorldTimerManager().SetTimer(
		ClearAlertTimer,
		[WeakPtr]()
		{
			if (WeakPtr.IsValid())
			{
				WeakPtr->SetAlerted(false);
			}
		},
		ClearTime,
		false
	);
}


