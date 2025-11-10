// Fill out your copyright notice in the Description page of Project Settings.


#include "AssassinAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyAssassin.h"
#include "GameFramework/CharacterMovementComponent.h"

AAssassinAIController::AAssassinAIController()
{
	BlackboardComp = CreateDefaultSubobject<UBlackboardComponent>(TEXT("Blackboard"));
}

void AAssassinAIController::StartBehaviorTree()
{
	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
}

void AAssassinAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (BlackboardComp)
	{
		BlackboardComp->SetValueAsBool(TEXT("bIsInAttackRange"), false);
		BlackboardComp->SetValueAsBool(TEXT("bShouldFlee"), false);

		StartBehaviorTree();
	}

	AIChar = Cast<AEnemyBase>(InPawn);
}

void AAssassinAIController::BeginPlay()
{
	Super::BeginPlay();

	PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
}

void AAssassinAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (BlackboardComp && !BlackboardComp->GetValueAsObject(TEXT("TargetActor")))
	{
		BlackboardComp->SetValueAsObject(TEXT("TargetActor"), PlayerPawn);
		UE_LOG(LogTemp, Error, TEXT("test"));
	}
}

bool AAssassinAIController::IsVisibleToPlayer()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC) return false;
	ACharacterBase* Player = Cast<ACharacterBase>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (!Player) return false;
	AEnemyBase* Enemy = Cast<AEnemyBase>(GetPawn());
	if (!Enemy) return false;

	FVector CamLoc;
	FRotator CamRot;
	PC->GetPlayerViewPoint(CamLoc, CamRot);

	FVector ToEnemy = (Enemy->GetActorLocation() - CamLoc).GetSafeNormal();
	float Dot = FVector::DotProduct(CamRot.Vector(), ToEnemy);
	bool bInViewAngle = Dot > 0.173f;

	if (!bInViewAngle)
	{
		Enemy->GetCharacterMovement()->MaxWalkSpeed = Enemy->WalkSpeed;
		return false;
	}

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Player);
	Params.bTraceComplex = true;
	

	GetWorld()->LineTraceSingleByChannel(
		Hit,
		CamLoc,
		Enemy->GetActorLocation(),
		ECC_GameTraceChannel2,
		Params
	);

	if ((Hit.GetActor() == Enemy))
	{
		Enemy->GetCharacterMovement()->MaxWalkSpeed = Enemy->WalkSpeed * Enemy->WalkMultiplyer;
	}
	else
	{
		Enemy->GetCharacterMovement()->MaxWalkSpeed = Enemy->WalkSpeed;
	}
	return (Hit.GetActor() == Enemy);
}

UBlackboardComponent* AAssassinAIController::GetBlackboardComp() const
{
	return BlackboardComp;
}