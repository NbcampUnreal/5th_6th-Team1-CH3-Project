// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "EnemyBase.generated.h"



UCLASS(Abstract)
class TEAMPROJECT_TEAM_1_API AEnemyBase : public ACharacterBase
{
	GENERATED_BODY()
public:
	AEnemyBase();

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TMap<FString, float> DamageMultipliers;

	float GetDamageMultiplier(const FName& BoneName) const;

	UFUNCTION()
	virtual void AlertNearbyEnemies(AActor* InstigatorActor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alert")
	bool bIsAlerted = false;

	UFUNCTION()
	void SetAlerted(bool IsAlerted);

	FTimerHandle ClearAlertTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alert")
	float ClearTime = 5.f;

	UFUNCTION()
	void SetClearAlert();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alert")
	float AlertRadius = 1000.f;

	virtual void Die() override;

	virtual ~AEnemyBase() = default;

	UFUNCTION()
	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser
	)override;

	FTimerHandle DeadTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dead")
	float DestroyInterval = 5.f;

	UFUNCTION()
	virtual void DestroyEnemy();

	FTimerHandle SoundTimerHandle;

	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundBase* MonsterSound;

	UPROPERTY(EditAnywhere, Category = "Sound")
	float SoundInterval = 5.f;

	virtual void BeginPlay() override;

	UFUNCTION()
	void PlayVoiceSound();

	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundAttenuation* AttenuationSettings;

};
