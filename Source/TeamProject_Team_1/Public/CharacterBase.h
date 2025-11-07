#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterBase.generated.h"

class AWeaponbase;

UCLASS(Abstract)
class TEAMPROJECT_TEAM_1_API ACharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	ACharacterBase();

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float HP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float MaxHP = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float WalkSpeed = 400.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float WalkMultiplyer = 2.f;

	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
<<<<<<< HEAD
	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser
	)override;

	UFUNCTION(BlueprintCallable)
=======
>>>>>>> f7d3355509c49b44a1093e8e1bce022d4cc206fd
	virtual void Die();

	virtual void AttachmentWeaponMeshes(AWeaponbase* Weapon);

	virtual void EquipWeapon();

	UPROPERTY(EditAnywhere, Category = "Weapons")
	FName ThirdPersonWeaponSocket = FName("HandGrip_R");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundBase* FootStepSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundAttenuation* FootStepSoundAttenuation;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	AWeaponbase* CurrentWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	UAnimMontage* DeadMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TSubclassOf<AWeaponbase> WeaponClass;

	UFUNCTION()
	virtual void PlayMontage(UAnimMontage* Montage, float PlayRate = 1.f);

	FOnMontageEnded DefaultMontageEndDelegate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Component")
	USkeletalMeshComponent* FPSMeshComp = nullptr;

	UFUNCTION()
	virtual void PlayFootStepSound();

	FTimerHandle FootStepSoundHandle;

	UFUNCTION()
	virtual void StartFootStepSound();
	UFUNCTION()
	virtual void StopFootStepSound();

	UFUNCTION()
	void UpdateFootStepInterval();


	UPROPERTY(BlueprintReadOnly,Category = "Dead")
	bool IsDead = false;

	float MontageLength;

};