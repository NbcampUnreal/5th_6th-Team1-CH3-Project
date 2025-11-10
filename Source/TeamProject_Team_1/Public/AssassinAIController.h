// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AssassinAIController.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UBehaviorTree;
class AEnemyBase;

UCLASS()
class TEAMPROJECT_TEAM_1_API AAssassinAIController : public AAIController
{
	GENERATED_BODY()
public:
	AAssassinAIController();

	void StartBehaviorTree();

	UBlackboardComponent* GetBlackboardComp() const;

	UPROPERTY()
	AEnemyBase* AIChar;

	UPROPERTY()
	APawn* PlayerPawn;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UBlackboardComponent* BlackboardComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	UBehaviorTree* BehaviorTreeAsset;

public:
	UFUNCTION()
	bool IsVisibleToPlayer();
};
