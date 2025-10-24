// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "FPSPlayerController.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Weapon.h"
#include "TimerManager.h"
#include "Perception/AISense_Sight.h"

APlayerCharacter::APlayerCharacter():
	MoveAction(nullptr),
	JumpAction(nullptr),
	SprintAction(nullptr),
	LookAction(nullptr)
{
	PrimaryActorTick.bCanEverTick = true;

	/*SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.f;
	SpringArmComp->bUsePawnControlRotation = true; //캐릭터 이동 모습 확인용*/

	SkeletalComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FPS Mesh"));

	SkeletalComp->SetupAttachment(GetMesh());
	SkeletalComp->SetOnlyOwnerSee(true);
	SkeletalComp->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	SkeletalComp->SetCollisionProfileName(FName("NoCollision"));

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SkeletalComp,FName("head"));
	CameraComp->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	CameraComp->bUsePawnControlRotation = true;
	CameraComp->bEnableFirstPersonFieldOfView = true;
	CameraComp->bEnableFirstPersonScale = true;
	CameraComp->FirstPersonFieldOfView = 70.0f;
	CameraComp->FirstPersonScale = 0.6f;

	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;
	
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("Stimuli Source"));
}



void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AFPSPlayerController* PC = Cast<AFPSPlayerController>(GetController())){
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::DoJumpStart);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoJumpEnd);

			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::MoveInput);

			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::LookInput);

			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &APlayerCharacter::DoStartFiring);
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoStopFiring);

			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &APlayerCharacter::DoStartAiming);
			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoStopAiming);

			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Triggered, this, &APlayerCharacter::StartSprint);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopSprint);
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (WeaponClass)
	{
		AWeapon* SpawnedWeapon = GetWorld()->SpawnActor<AWeapon>(WeaponClass);
		AttachmentWeaponMeshes(SpawnedWeapon);
	}
	
	if (StimuliSource)
	{
		StimuliSource->RegisterForSense(TSubclassOf<UAISense_Sight>());
		StimuliSource->RegisterWithPerceptionSystem();
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APlayerCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void APlayerCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void APlayerCharacter::DoJumpStart()
{
	if (CurrentStamina <= 10) return;

	CurrentStamina = FMath::Clamp(CurrentStamina - JumpStaminaValue, 0.f, 100.f);
	GetWorld()->GetTimerManager().ClearTimer(StaminaChange);
	Jump();
}

void APlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	if (IsSprint)
	{
		GetWorld()->GetTimerManager().ClearTimer(StaminaChange);
		GetWorld()->GetTimerManager().SetTimer(
			StaminaChange,
			this,
			&APlayerCharacter::ReduceStamina,
			0.2f,
			true
		);
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(StaminaChange);
		GetWorld()->GetTimerManager().SetTimer(
			StaminaChange,
			this,
			&APlayerCharacter::RestoreStamina,
			0.2f,
			true
		);
	}
}

void APlayerCharacter::DoJumpEnd()
{
	StopJumping();
}

void APlayerCharacter::LookInput(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	DoAim(LookAxisVector.X,LookAxisVector.Y);
}

void APlayerCharacter::MoveInput(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	DoMove(MovementVector.X, MovementVector.Y);
}

void APlayerCharacter::DoStartFiring()
{
	UE_LOG(LogTemp, Error, TEXT("Fire"));
}

void APlayerCharacter::DoStopFiring()
{
}

void APlayerCharacter::DoStartAiming()
{
	IsAiming = true;
	StopSprint();
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * AimSpeedMultiplyer;
}

void APlayerCharacter::DoStopAiming()
{
	IsAiming = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void APlayerCharacter::StartSprint()
{
	if (IsSprint || CurrentStamina <= 0 || IsAiming) return;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * WalkMultiplyer;
	
	IsSprint = true;

	if (!GetCharacterMovement()->IsFalling()) {

		GetWorld()->GetTimerManager().SetTimer(
			StaminaChange,
			this,
			&APlayerCharacter::ReduceStamina,
			0.2f,
			true
		);
	}
}

void APlayerCharacter::StopSprint()
{
	if (!IsSprint) return;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	IsSprint = false;

	if (!GetCharacterMovement()->IsFalling()) {
		GetWorld()->GetTimerManager().ClearTimer(StaminaChange);
		GetWorld()->GetTimerManager().SetTimer(
			StaminaChange,
			this,
			&APlayerCharacter::RestoreStamina,
			0.2f,
			true
		);
	}
	
}

void APlayerCharacter::ReduceStamina()
{
	if (IsSprint && !GetCharacterMovement()->IsFalling())
	{
		CurrentStamina = FMath::Clamp(CurrentStamina - ReduceStaminaValue, 0.f, MaxStamina);
		if (CurrentStamina <= 0)
		{
			StopSprint();
		}
	}
}

void APlayerCharacter::RestoreStamina()
{	
	CurrentStamina = FMath::Clamp(CurrentStamina + RestoreStaminaValue, 0.f, MaxStamina);	
}

void APlayerCharacter::AttachmentWeaponMeshes(AWeapon* Weapon)
{
	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);

	Weapon->AttachToActor(this, AttachmentRule);

	Weapon->GetFirstPersonMesh()->AttachToComponent(SkeletalComp, AttachmentRule, FirstPersonWeaponSocket);
	Weapon->GetThirdPersonMesh()->AttachToComponent(GetMesh(), AttachmentRule, FirstPersonWeaponSocket);

}

