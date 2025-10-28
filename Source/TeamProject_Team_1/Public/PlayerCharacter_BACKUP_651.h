// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "PlayerCharacter.generated.h"



class AWeapon;
class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UAIPerceptionStimuliSourceComponent;
class UInventoryComponent;
class UItemWidget;
class UInventoryWidget;
class AFPSPlayerController;
struct FInputActionValue;


UCLASS()
class TEAMPROJECT_TEAM_1_API APlayerCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	//USpringArmComponent* SpringArmComp;//캐릭터 이동확인용

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* SkeletalComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere)
	UInventoryComponent* InventoryComponent;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> ItemWidgetClass;
	UItemWidget* ItemWidget;
	UInventoryWidget* InventoryWidget;

	AFPSPlayerController* PlayerControllerRef;

	float SpeedModifier = 1.f;

	void ApplyStaminaDrain(float DeltaTime);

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

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;

	APlayerController* GetPlayerController;

	UPROPERTY(EditAnywhere, Category = "Weapons")
	FName FirstPersonWeaponSocket = FName("HandGrip_R");

	UPROPERTY(EditAnywhere, Category = "Weapons")
	FName ThirdPersonWeaponSocket = FName("HandGrip_R");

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

public:
	void AttachmentWeaponMeshes(AWeapon* Weapon);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void ToggleInventory();

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Weapon")
	TSubclassOf<AWeapon> WeaponClass;

	AActor* ItemToAdd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float MaxStamina = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float CurrentStamina = MaxStamina;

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

<<<<<<< HEAD
	bool bCanRestoreStamina = true;
	FTimerHandle StaminaRestoreDelayHandle;
=======
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	AWeapon* CurrentWeapon;

	FTimerHandle StaminaChange;
>>>>>>> a759b011c212edb7f99cb1158cafb0294f6c5c3b

	FTimerHandle StaminaChange;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	bool bCanInteract = true;

	FTimerHandle TimerHandle_InteractDelay;

};
