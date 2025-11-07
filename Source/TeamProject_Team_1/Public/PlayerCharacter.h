// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "PlayerCharacter.generated.h"

class AWeapon;
class USpringArmComponent;
class UCameraComponent;
class UTimelineComponent;
class UCurveFloat;
class UInputAction;
class UAIPerceptionStimuliSourceComponent;
class UInventoryComponent;
class UItemWidget;
class UInventoryWidget;
class AFPSPlayerController;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponEquipped, AWeapon*, NewWeapon);

UCLASS()
class TEAMPROJECT_TEAM_1_API APlayerCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere)
	UInventoryComponent* InventoryComponent;

	UPROPERTY(EditAnywhere, Category = "DeathCam")
	USpringArmComponent* DeathCamSpringArm;

	UPROPERTY(EditAnywhere, Category = "DeathCam")
	UCameraComponent* DeathCam;

	UPROPERTY(EditAnywhere)
	UTimelineComponent* DeathCamTimeline;

	UPROPERTY(EditAnywhere, Category = "DeathCam|Timeline")
	UCurveFloat* ArmLengthCurve;

	UFUNCTION()
	void TimelineProgress(float Value);

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> ItemWidgetClass;

	UItemWidget* ItemWidget;
	UInventoryWidget* InventoryWidget;

	AFPSPlayerController* PlayerControllerRef;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* FireAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* AimAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* InventoryAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ReloadAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* KillTest;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;

	APlayerController* GetPlayerController;

	UPROPERTY(EditAnywhere, Category = "Weapons")
	FName FirstPersonWeaponSocket = FName("HandGrip_R");

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAIPerceptionStimuliSourceComponent* StimuliSource;

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoAim(float Yaw, float Pitch);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoMove(float Right, float Forward);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoJumpStart();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoJumpEnd();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void LookInput(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void MoveInput(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoStartFiring();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoStopFiring();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoStartAiming();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoStopAiming();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void StartSprint();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void StopSprint();

	UFUNCTION(BlueprintCallable, Category = "State")
	void ReduceStamina();

	UFUNCTION(BlueprintCallable, Category = "State")
	void RestoreStamina();

	void HandleStamina();


	UFUNCTION(BlueprintCallable, Category = "State")
	void Landed(const FHitResult& Hit);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void Interact();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoReload();

	UFUNCTION()
	void StopMoveInput();

	UFUNCTION()
	void StartMoveInput();
public:

	UFUNCTION(BlueprintCallable, Category = "Input")
	void ToggleInventory();

	AActor* ItemToAdd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float MaxStamina = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float CurrentStamina = MaxStamina;

	void UpdateMovementSpeed();

	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser
	)override;

	bool bIsInShopArea = false;

	void AddMoney(float amount);

	void AddHealth(float amount);

	float GetMoney() const;

	void SetInjectorValue(float amount);

	void ApplyInjectorEffect(float Duration);

	void ResetInjectorValue();

	float InjectorAmount = 0.f;

	FTimerHandle InjectorResetTimer;

	UPROPERTY(BlueprintAssignable, Category = "Event")
	FOnWeaponEquipped OnWeaponEquipped;

	UFUNCTION()
	AWeapon* GetWeaponRef();

	virtual void EquipWeapon() override;

	void Die() override;

protected:
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "State")
	bool IsAiming = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	bool IsSprint = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float ReduceStaminaValue = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float RestoreStaminaValue = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float JumpStaminaValue = 15.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float AimSpeedMultiplyer = 0.5f;

	bool bCanRestoreStamina = true;
	FTimerHandle StaminaRestoreDelayHandle;

	FTimerHandle StaminaChange;

	float BaseWalkSpeed = 400.f;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	bool bCanInteract = true;

	FTimerHandle TimerHandle_InteractDelay;

	virtual void AttachmentWeaponMeshes(AWeaponbase* Weapon) override;


	void OnSlowMotionEnd();

	bool IsDying = false;

	bool bIsMove = false;

	FTimerHandle SlowMotionHandle;

	//shop
	float Money = 0;

};
