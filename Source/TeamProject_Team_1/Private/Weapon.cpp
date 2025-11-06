// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerCharacter.h"
#include "GameFramework/PlayerController.h"
#include "FPSPlayerController.h"
#include "AIController.h"
#include "FPSHUD.h"
#include "Components/DecalComponent.h"
#include "EnemyAIController.h"
#include "CharacterBase.h"

AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(RootComponent);

	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));
	FirstPersonMesh->SetupAttachment(RootComponent);

	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	FirstPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	FirstPersonMesh->bOnlyOwnerSee = true;

	ThirdPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Third Person Mesh"));
	ThirdPersonMesh->SetupAttachment(RootComponent);

	ThirdPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	ThirdPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::WorldSpaceRepresentation);
	ThirdPersonMesh->bOwnerNoSee = true;

	FireSoundAttenuation = CreateDefaultSubobject<USoundAttenuation>(TEXT("FireSoundAttenuation"));

	FireSoundAttenuation->Attenuation.bAttenuate = true;
	FireSoundAttenuation->Attenuation.bSpatialize = true;
	FireSoundAttenuation->Attenuation.AttenuationShape = EAttenuationShape::Sphere;
	FireSoundAttenuation->Attenuation.AttenuationShapeExtents = FVector(4000.0f);
	FireSoundAttenuation->Attenuation.FalloffDistance = 1000.0f;

	ReloadSoundAttenuation = CreateDefaultSubobject<USoundAttenuation>(TEXT("ReloadSoundAttenuation"));
	
	ReloadSoundAttenuation->Attenuation.bAttenuate = true;
	ReloadSoundAttenuation->Attenuation.bSpatialize = true;
	ReloadSoundAttenuation->Attenuation.AttenuationShape = EAttenuationShape::Sphere;
	ReloadSoundAttenuation->Attenuation.AttenuationShapeExtents = FVector(1500.0f);
	ReloadSoundAttenuation->Attenuation.FalloffDistance = 500.0f;
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

	CurrentBullet = MaxBullet;

	OwnerPawn = Cast<APawn>(GetOwner());
	Controller = Cast<AController>(OwnerPawn->GetController());
	PC = Cast<APlayerController>(Controller);
	if (PC)
	{
		this->PC = PC;
		UE_LOG(LogTemp, Error, TEXT("PC is ON"));
	}
	AC = Cast<AAIController>(Controller);
	if (AC)
	{
		this->AC = AC;
		UE_LOG(LogTemp, Error, TEXT("AC is ON"));
	}
	
	Damage = 20.f;


}



void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TargetCrosshairSpread = FMath::FInterpTo(TargetCrosshairSpread, SpreadDegrees, DeltaTime, SpreadDecreaseSpeed);

	if (PC)
	{
		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(PC);
		if (PlayerController && PlayerController->HUDWidgetRef && PlayerController->HUDWidgetRef)
		{
			PlayerController->HUDWidgetRef->UpdateSpread(TargetCrosshairSpread, DeltaTime);
		}
	}

	if (!FMath::IsNearlyZero(CurrentRecoilPitch))
	{
		float ApplyAmountPitnch = FMath::FInterpTo(0.f, CurrentRecoilPitch, DeltaTime, InterpSpeed);
		if (PC)
		{
			PC->AddPitchInput(-ApplyAmountPitnch);
		}

		CurrentRecoilPitch -= ApplyAmountPitnch;
		if (FMath::IsNearlyZero(CurrentRecoilPitch))
		{
			CurrentRecoilPitch = 0.f;
		}
	}
	if (!FMath::IsNearlyZero(CurrentRecoilYaw))
	{
		float ApplyAmountYaw = FMath::FInterpTo(0.f, CurrentRecoilYaw, DeltaTime, InterpSpeed);
		if (PC)
		{
			PC->AddYawInput(ApplyAmountYaw);
		}

		CurrentRecoilYaw -= ApplyAmountYaw;
		if (FMath::IsNearlyZero(CurrentRecoilYaw))
		{
			CurrentRecoilYaw = 0.f;
		}
	}
}

void AWeapon::OnReloadMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != ReloadMontage) return;

	if (!bInterrupted)
	{
		OnReloadFinished();
	}
	else
	{
		bIsReload = false;
		OnReloadFinishedDelegate.Broadcast();
	}
}

void AWeapon::OnReloadFinished()
{
	CurrentBullet = MaxBullet;
	bIsReload = false;

	if (PC)
	{
		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(PC);

		if (PlayerController)
		{
			PlayerController->HUDWidgetRef->SetAmmo();
		}

	}

	OnReloadFinishedDelegate.Broadcast();
}

void AWeapon::Fire()
{

	if (!OwnerPawn) return;
	if (!Controller) return;

	if (CurrentBullet == 0) 
	{
		StopAttack();
		return;
	}

	--CurrentBullet;
	++ContinuousShotCount;

	TargetCrosshairSpread = FMath::Clamp(TargetCrosshairSpread + SpreadIncreasePerShot, SpreadDegrees, MaxCrosshairSpread);

	FVector EyeLocation;
	FRotator EyeRotation;

	if (PC)
	{
		PC->GetPlayerViewPoint(EyeLocation, EyeRotation);
		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(PC);

		if (PlayerController)
		{
			PlayerController->HUDWidgetRef->SetAmmo();
		}
		
	}
	else if (AC)
	{
		EyeLocation = OwnerPawn->GetActorLocation() + FVector(0, 0, 50);
		EyeRotation = OwnerPawn->GetActorRotation();
	}

	CurrentSpreadDegrees = FMath::Clamp(SpreadDegrees + ContinuousShotCount, SpreadDegrees, 6.f);
	float HalfRad = FMath::DegreesToRadians(CurrentSpreadDegrees * 0.5);
	FVector ShotDirection = FMath::VRandCone(EyeRotation.Vector(), HalfRad);

	FVector TraceEnd = EyeLocation + (ShotDirection * Range);

	MuzzleLoc = ThirdPersonMesh->GetSocketLocation(MuzzleSocketName);
	MuzzleRot = ThirdPersonMesh->GetSocketRotation(MuzzleSocketName);

	if (FireSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			FireSound,
			MuzzleLoc,
			1.0f,
			1.0f,
			0.0f,
			FireSoundAttenuation
		);
	}

	if (MuzzleFlashFX)
	{
		UGameplayStatics::SpawnEmitterAttached(
			MuzzleFlashFX,
			ThirdPersonMesh,
			MuzzleSocketName,
			FVector::ZeroVector,
			FRotator(0.f,90.f,0.f),
			EAttachLocation::SnapToTargetIncludingScale,
			true
		);
	}

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(OwnerPawn);
	QueryParams.bTraceComplex = true;

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		EyeLocation,
		TraceEnd,
		ECC_GameTraceChannel1,
		QueryParams
	);

	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (HitActor)
		{
			UGameplayStatics::ApplyPointDamage(
				HitActor,
				Damage,
				ShotDirection,
				HitResult,
				Controller,
				this,
				DamageType
			);
		}

		TraceEnd = HitResult.ImpactPoint;

		

		auto Decal = UGameplayStatics::SpawnDecalAtLocation(
			GetWorld(),
			BulletHoleDecalMaterial, 
			FVector(5.f, 5.f, 5.f),  
			HitResult.ImpactPoint,  
			HitResult.ImpactNormal.Rotation(),
			10.f
		);

		

		if (Decal)
		{
			Decal->SetFadeScreenSize(0.002f);
		}
		/*if (ImpactEffect)
		{
			UGameplayStatics::SpawnEmitterAtLocation(
				GetWorld(),
				ImpactEffect,
				HitResult.ImpactPoint,
				HitResult.ImpactNormal.Rotation()
			);
		}*/

		UE_LOG(LogTemp, Error, TEXT("Hit %s"), *HitActor->GetName());
	}
	Applyrecoil();
}



void AWeapon::StartAttack()
{
	if (bIsFire || bIsReload) return;
	bIsFire = true;
	Fire();
	GetWorldTimerManager().SetTimer(
		TimerHandle_TimeBetweenShots,
		this,
		&AWeapon::Fire,
		TimeBetweensShots,
		true
	);
}

void AWeapon::StopAttack()
{
	if (bIsReload) return;
	GetWorldTimerManager().ClearTimer(TimerHandle_TimeBetweenShots);
	bIsFire = false;
	ContinuousShotCount = 0;
}

void AWeapon::Applyrecoil()
{
	if (!OwnerPawn) return;
	if (!PC) return;
	CurrentRecoilPitch = RecoilPitch;
	CurrentRecoilYaw = FMath::RandRange(-RecoilYawMax, RecoilYawMax);
}

void AWeapon::Reload()
{
	if (bIsReload) return;
	StopAttack();
	bIsReload = true;
	ACharacterBase* CharacterBase = Cast<ACharacterBase>(OwnerPawn);
	if (CharacterBase)
	{
		if (ReloadMontage) 
		{
			CharacterBase->PlayMontage(ReloadMontage);
			if (ReloadSound)
			{
				UGameplayStatics::PlaySoundAtLocation(
					this,
					ReloadSound,
					GetActorLocation(),
					1.0f,
					1.0f,
					0.0f,
					ReloadSoundAttenuation
				);
			}
		}
	}

	UAnimInstance* ThirdAnim = CharacterBase->GetMesh()->GetAnimInstance();
	if (ThirdAnim)
	{
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &AWeapon::OnReloadMontageEnded);
		ThirdAnim->Montage_SetEndDelegate(EndDelegate, ReloadMontage);
	}
}