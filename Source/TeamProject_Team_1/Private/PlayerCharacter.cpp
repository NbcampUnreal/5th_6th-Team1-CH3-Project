#include "PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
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
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "InventoryComponent.h"
#include "FPSItemBase.h"
#include "InventoryGridWidget.h"
#include "FPSItemInterface.h"
#include "FPSGameInstance.h"
#include "ItemWidget.h"
#include "InventoryWidget.h"
#include "FPSHUD.h"
#include "FPSGameState.h"
#include "Components/VerticalBox.h"
#include "StatusIconType.h"
#include "Components/TimelineComponent.h"


APlayerCharacter::APlayerCharacter() :
	MoveAction(nullptr),
	JumpAction(nullptr),
	SprintAction(nullptr),
	LookAction(nullptr),
	ReloadAction(nullptr)
{
	PrimaryActorTick.bCanEverTick = true;

	FPSMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FPS Mesh"));

	FPSMeshComp->SetupAttachment(GetMesh());
	FPSMeshComp->SetOnlyOwnerSee(true);
	FPSMeshComp->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FPSMeshComp->SetCollisionProfileName(FName("NoCollision"));

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(FPSMeshComp, FName("head"));
	CameraComp->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	CameraComp->bUsePawnControlRotation = true;
	CameraComp->bEnableFirstPersonFieldOfView = true;
	CameraComp->bEnableFirstPersonScale = true;
	CameraComp->FirstPersonFieldOfView = 70.0f;
	CameraComp->FirstPersonScale = 0.6f;

	DeathCamSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("DeathCamSpringArm"));
	DeathCamSpringArm->SetupAttachment(GetCapsuleComponent());
	DeathCamSpringArm->TargetArmLength = 0.f;

	DeathCam = CreateDefaultSubobject<UCameraComponent>(TEXT("DeathCam"));
	DeathCam->SetupAttachment(DeathCamSpringArm);

	DeathCamSpringArm->bUsePawnControlRotation = false;
	DeathCamSpringArm->bInheritPitch = false;
	DeathCamSpringArm->bInheritYaw = false;
	DeathCamSpringArm->bInheritRoll = false;

	DeathCamTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("DeathCamTimeline"));

	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;


	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("Stimuli Source"));
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));

	MaxHP = 100.f;
	//HP = MaxHP;
	HP = 30.f;

	ReduceStaminaValue = 1.f;
	RestoreStaminaValue = 2.f;

	EquipWeapon();
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AFPSPlayerController* PC = Cast<AFPSPlayerController>(GetController())) {
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::DoJumpStart);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoJumpEnd);

			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Started, this, &APlayerCharacter::StartMoveInput);
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::MoveInput);
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopMoveInput);

			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::LookInput);

			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &APlayerCharacter::DoStartFiring);
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoStopFiring);

			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &APlayerCharacter::DoStartAiming);
			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoStopAiming);

			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Triggered, this, &APlayerCharacter::StartSprint);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopSprint);

			EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Started, this, &APlayerCharacter::ToggleInventory);

			EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &APlayerCharacter::Interact);

			EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &APlayerCharacter::DoReload);

			EnhancedInputComponent->BindAction(KillTest, ETriggerEvent::Started, this, &APlayerCharacter::Die);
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

	if (StimuliSource)
	{
		StimuliSource->RegisterForSense(TSubclassOf<UAISense_Sight>());
		StimuliSource->RegisterWithPerceptionSystem();
	}

	if (ArmLengthCurve)
	{
		FOnTimelineFloat ProgressFunction;
		ProgressFunction.BindUFunction(this, FName("TimelineProgress"));
		DeathCamTimeline->AddInterpFloat(ArmLengthCurve, ProgressFunction);
	}

	GetPlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (GetPlayerController)
	{
		PlayerControllerRef = Cast<AFPSPlayerController>(GetPlayerController);

		if (InventoryWidgetClass)
		{
			InventoryWidget = CreateWidget<UInventoryWidget>(GetWorld(), InventoryWidgetClass);
			InventoryWidget->SetOwningPlayer(PlayerControllerRef);
			InventoryWidget->AddToViewport();
			InventoryWidget->SetVisibility(ESlateVisibility::Collapsed);
		}

	}

	AFPSGameState* GameState = GetWorld() ? GetWorld()->GetGameState<AFPSGameState>() : nullptr;
	if (GameState)
	{
		Money = GameState->GameInstanceRef->TotalMoney;
		HP = GameState->GameInstanceRef->SavedHP;
		PlayerControllerRef->HUDWidgetRef->SetHealthBar();
		PlayerControllerRef->HUDWidgetRef->SetMission();
	}

	if (InventoryComponent)
	{
		InventoryComponent->Items.SetNum(InventoryComponent->Colums * InventoryComponent->Rows);
		//InventoryComponent->LoadInventory();
	}

}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APlayerCharacter::AttachmentWeaponMeshes(AWeaponbase* Weapon)
{
	if (!Weapon) return;

	Super::AttachmentWeaponMeshes(Weapon);

	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);

	Weapon->AttachToComponent(FPSMeshComp, AttachmentRule, FirstPersonWeaponSocket);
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

	StopFootStepSound();

	CurrentStamina = FMath::Clamp(CurrentStamina - JumpStaminaValue, 0.f, 100.f);

	PlayerControllerRef->HUDWidgetRef->SetStaminaBar();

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
			&APlayerCharacter::HandleStamina,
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
			&APlayerCharacter::HandleStamina,
			0.2f,
			true
		);
	}

	if (bIsMove)
	{
		StartFootStepSound();
	}
}

void APlayerCharacter::DoJumpEnd()
{
	StopJumping();
}

void APlayerCharacter::LookInput(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	DoAim(LookAxisVector.X, LookAxisVector.Y);
}

void APlayerCharacter::MoveInput(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	DoMove(MovementVector.X, MovementVector.Y);
}

void APlayerCharacter::DoStartFiring()
{
	CurrentWeapon->StartAttack();
}

void APlayerCharacter::DoStopFiring()
{
	CurrentWeapon->StopAttack();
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

	UpdateFootStepInterval();

	IsSprint = true;

	if (!GetCharacterMovement()->IsFalling()) 
	{
		TWeakObjectPtr<APlayerCharacter> WeakThis = this;

		GetWorld()->GetTimerManager().SetTimer(
			StaminaChange,
			[WeakThis]()
			{
				if (!WeakThis.IsValid()) return;
				WeakThis->HandleStamina();
			},
			0.1f,
			true
		);
	}
}

void APlayerCharacter::StopSprint()
{
	if (!IsSprint) return;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	UpdateFootStepInterval();

	IsSprint = false;

	if (!GetCharacterMovement()->IsFalling()) {
		GetWorld()->GetTimerManager().ClearTimer(StaminaChange);

		TWeakObjectPtr<APlayerCharacter> WeakThis = this;

		GetWorld()->GetTimerManager().SetTimer(
			StaminaChange,
			[WeakThis]()
			{
				if (!WeakThis.IsValid()) return;
				WeakThis->HandleStamina();
			},
			0.1f,
			true
		);
	}
}

void APlayerCharacter::ReduceStamina()
{
	const float BaseReduceValue = ReduceStaminaValue;
	const float SprintBonus = IsSprint ? 1.f : 0.f;

	CurrentStamina = FMath::Clamp(CurrentStamina - (BaseReduceValue + SprintBonus), 0.f, MaxStamina);

	if (PlayerControllerRef && PlayerControllerRef->HUDWidgetRef)
	{
		PlayerControllerRef->HUDWidgetRef->SetStaminaBar();
	}
}

void APlayerCharacter::RestoreStamina()
{	
	CurrentStamina = FMath::Clamp(CurrentStamina + RestoreStaminaValue, 0.f, MaxStamina);

	if (PlayerControllerRef && PlayerControllerRef->HUDWidgetRef)
	{
		PlayerControllerRef->HUDWidgetRef->SetStaminaBar();
	}
}

void APlayerCharacter::HandleStamina()
{
	if (!InventoryComponent) return;

	bool bOverMaxWeight = InventoryComponent->CurrentWeight > InventoryComponent->MaxWeight;

	if ((IsSprint && !GetCharacterMovement()->IsFalling()) || bOverMaxWeight)
	{
		if (CurrentStamina <= 0)
		{
			StopSprint();

			bCanRestoreStamina = false;

			GetWorldTimerManager().ClearTimer(StaminaRestoreDelayHandle);

			TWeakObjectPtr<APlayerCharacter> WeakThis = this;

			GetWorldTimerManager().SetTimer(
				StaminaRestoreDelayHandle,
				[WeakThis]() 
				{ 
					if(!WeakThis.IsValid()) return;
					WeakThis->bCanRestoreStamina = true;
				},
				1.5f, //restore delay
				false
			);
		}
		ReduceStamina();
	}
	else if (!IsSprint && !bOverMaxWeight && CurrentStamina < MaxStamina)
	{
		if (bCanRestoreStamina)
		{
			RestoreStamina();
		}
	}
}

void APlayerCharacter::UpdateMovementSpeed()
{
	if (!InventoryComponent) return;

	float CurrentWeight = InventoryComponent->CurrentWeight;
	float MaxWeight = InventoryComponent->MaxWeight;

	float NewSpeed = BaseWalkSpeed;

	if (CurrentWeight > MaxWeight)
	{
		NewSpeed *= 0.3f;
	}
	else if (CurrentWeight > MaxWeight * 0.8f)
	{
		NewSpeed *= 0.7f;
	}
	else
	{
		NewSpeed *= 1.f;
	}

	if (InjectorAmount > 0.f)
	{
		NewSpeed *= (1.f + InjectorAmount);
	}

	WalkSpeed = NewSpeed;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	UpdateFootStepInterval();
}

float APlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (IsDying) return 0;
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);


	if (PlayerControllerRef)
	{
		PlayerControllerRef->HUDWidgetRef->SetHealthBar();

		PlayerControllerRef->HUDWidgetRef->PlayDamageAnimation();
	}

	return ActualDamage;
}

void APlayerCharacter::AddMoney(float amount)
{
	if (PlayerControllerRef)
	{
		Money += amount;
		PlayerControllerRef->HUDWidgetRef->SetMission();
	}
}

float APlayerCharacter::GetMoney() const
{
	return Money;
}

void APlayerCharacter::SetInjectorValue(float amount)
{
	float DefaultReduceStamina = 1.f;
	float DefaultRestoreStamina = 2.f;
	
	ReduceStaminaValue -= DefaultReduceStamina * (1.f - amount);
	RestoreStaminaValue += DefaultRestoreStamina * (1.f - amount);

	InjectorAmount = amount;

	UpdateMovementSpeed();
}

void APlayerCharacter::ApplyInjectorEffect(float Duration)
{
	SetInjectorValue(0.5f);

	GetWorldTimerManager().SetTimer(
		InjectorResetTimer,
		this,
		&APlayerCharacter::ResetInjectorValue,
		Duration,
		false
	);

	PlayerControllerRef->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedUp, true);
	PlayerControllerRef->HUDWidgetRef->SetIconVisibility(EStatusIconType::StaminaUp, true);
}

void APlayerCharacter::ResetInjectorValue()
{
	ReduceStaminaValue = 1.f;
	RestoreStaminaValue = 2.f;

	PlayerControllerRef->HUDWidgetRef->SetIconVisibility(EStatusIconType::SpeedUp, false);
	PlayerControllerRef->HUDWidgetRef->SetIconVisibility(EStatusIconType::StaminaUp, false);

	UpdateMovementSpeed();
}

AWeapon* APlayerCharacter::GetWeaponRef()
{
	if (CurrentWeapon)
	{
		return Cast<AWeapon>(CurrentWeapon);
	}

	return nullptr;
}

void APlayerCharacter::EquipWeapon()
{
	Super::EquipWeapon();

	if (CurrentWeapon)
	{
		OnWeaponEquipped.Broadcast(GetWeaponRef());
	}
}

void APlayerCharacter::AddHealth(float amount)
{
	HP = FMath::Clamp(HP + amount, 0.0f, MaxHP);

	if (PlayerControllerRef && PlayerControllerRef->HUDWidgetRef)
	{
		PlayerControllerRef->HUDWidgetRef->SetHealthBar();
	}
}

void APlayerCharacter::Interact()
{
	if (!bCanInteract) return;
	bCanInteract = false;

	TWeakObjectPtr<APlayerCharacter> WeakThis = this;

	GetWorldTimerManager().SetTimer(
		TimerHandle_InteractDelay,
		[WeakThis]() 
		{
			if (!WeakThis.IsValid()) return;
			WeakThis->bCanInteract = true;
		},
		0.2f,
		false);

	FVector Start = CameraComp->GetComponentLocation();
	FVector End = Start + (CameraComp->GetForwardVector() * 250.f);

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	//Debug
	DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 1.0f, 0, 1.0f);

	if (bHit && Hit.GetActor())
	{
		ItemToAdd = Hit.GetActor();

		AFPSItemBase* Item = Cast<AFPSItemBase>(ItemToAdd);

		if (ItemToAdd->GetClass()->ImplementsInterface(UFPSItemInterface::StaticClass()))
		{
			IFPSItemInterface::Execute_Interact(Item, this);
		}

	}
}

void APlayerCharacter::DoReload()
{
	CurrentWeapon->Reload();
}

void APlayerCharacter::StopMoveInput()
{
	bIsMove = false;
	StopFootStepSound();
}

void APlayerCharacter::StartMoveInput()
{
	bIsMove = true;
	StartFootStepSound();
}

void APlayerCharacter::ToggleInventory()
{
	if (InventoryWidget->GetVisibility() == ESlateVisibility::Collapsed)
	{
		InventoryWidget->SetVisibility(ESlateVisibility::Visible);
		PlayerControllerRef->SetInputMode(FInputModeGameAndUI());
		PlayerControllerRef->SetShowMouseCursor(true);

		PlayerControllerRef->HUDWidgetRef->PlayInventorySound();
	}
	else
	{
		UInventoryGridWidget* Grid = InventoryComponent->InventoryGridWidgetRef;

		for (int32 i = 0; i < Grid->GridCanvas->GetChildrenCount(); ++i)
		{
			if (UItemWidget* IW = Cast<UItemWidget>(Grid->GridCanvas->GetChildAt(i)))
			{
				IW->SetSelected(false);
			}
		}

		InventoryWidget->Vertical_ItemData->SetVisibility(ESlateVisibility::Hidden);
		InventoryWidget->SetVisibility(ESlateVisibility::Collapsed);
		PlayerControllerRef->SetInputMode(FInputModeGameOnly());
		PlayerControllerRef->SetShowMouseCursor(false);
	}
}

void APlayerCharacter::Die()
{
	GetMesh()->bPauseAnims = true;
	GetMesh()->bNoSkeletonUpdate = true;

	if (!PlayerControllerRef) return;
	if (IsDying) return;


	IsDying = true;

	if (PlayerControllerRef && PlayerControllerRef->HUDWidgetRef)
	{
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().ClearAllTimersForObject(PlayerControllerRef->HUDWidgetRef);
		}
		PlayerControllerRef->HUDWidgetRef->RemoveFromParent();
	}
	
	if (AFPSGameState* GameState = Cast<AFPSGameState>(GetWorld()->GetGameState()))
	{
		GameState->StopBGM();
	}

	CameraComp->Deactivate();
	DeathCam->Activate();

	PlayerControllerRef->SetInputMode(FInputModeUIOnly());
	PlayerControllerRef->SetViewTargetWithBlend(this, 0.0f);

	FPSMeshComp->SetSimulatePhysics(true);
	FPSMeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->DisableMovement();

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.3f);

	if (DeathCamTimeline && ArmLengthCurve)
	{
		DeathCamTimeline->PlayFromStart();
	}

	GetWorldTimerManager().SetTimer(
		SlowMotionHandle,
		this,
		&APlayerCharacter::OnSlowMotionEnd,
		1.f,
		false
	);
}

void APlayerCharacter::OnSlowMotionEnd()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.f);

	PlayerControllerRef->ShowGameOverUI();
}

void APlayerCharacter::TimelineProgress(float Value)
{
	if (DeathCamSpringArm)
	{
		DeathCamSpringArm->TargetArmLength = FMath::Lerp(300.f, 700.f, Value);
	}
}
