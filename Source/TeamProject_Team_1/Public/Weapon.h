#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weaponbase.h"
#include "Weapon.generated.h"

class USkeletalMeshComponent;
class APlayerController;
class AAIController;
class UMeshComponent;

DECLARE_MULTICAST_DELEGATE(FOnReloadFinishedDelegate);

UCLASS()
class TEAMPROJECT_TEAM_1_API AWeapon : public AWeaponbase
{
	GENERATED_BODY()
	
public:	
	AWeapon();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* FirstPersonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* ThirdPersonMesh;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float RateOfFire = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	UAnimMontage* ReloadMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	UAnimMontage* WeaponReloadMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TSubclassOf<UDamageType> DamageType;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Effects")
	UParticleSystem* ImpactEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UMaterialInterface* BulletHoleDecalMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundBase* FireSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundBase* ReloadSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VFX")
	UParticleSystem* MuzzleFlashFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundAttenuation* ReloadSoundAttenuation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundAttenuation* FireSoundAttenuation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName MuzzleSocketName = TEXT("MuzzleSocket");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	FRotator CurrentRot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	FRotator TargetRot;

	FRotator MuzzleRot;
	FVector MuzzleLoc;
	float SpreadDregrees = 0.f;
	float MaxCrosshairSpread = 500.f;
	float SpreadIncreasePerShot = 30.f;
	float SpreadDecreaseSpeed = 15.f;

	float TargetCrosshairSpread;

	APawn* OwnerPawn;
	AController* Controller;
	APlayerController* PC;
	AAIController* AC;

public:
	FOnReloadFinishedDelegate OnReloadFinishedDelegate;

	virtual UMeshComponent* GetWeaponMesh() const override { return FirstPersonMesh; };

	virtual void StartAttack() override;

	virtual void StopAttack() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	int32 MaxBullet = 30;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	int32 CurrentBullet;

	FTimerHandle TimerHandle_TimeBetweenShots;
	float TimeBetweensShots = 60.f / RateOfFire;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float SpreadDegrees = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float CurrentSpreadDegrees = SpreadDegrees;

	int32 ContinuousShotCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	float RecoilPitch = 1.0f;
	float CurrentRecoilPitch = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|recoil")
	float RecoilYawMax = 0.3f;
	float CurrentRecoilYaw = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	bool bIsFire = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	bool bIsReload = false;

	float InterpSpeed = 30.f;

public:

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void Fire();

	UFUNCTION(BlueprintCallable, Category = "Weapon|recoil")
	void Applyrecoil();

	virtual void Reload() override;

	virtual void Tick(float DeltaTime);

	UFUNCTION()
	void OnReloadMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnReloadFinished();

};
