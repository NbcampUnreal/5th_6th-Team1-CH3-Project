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
#include "FPSPlayerController.h"

// Sets default values
AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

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

}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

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
}



void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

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

void AWeapon::Fire()
{
	if (!OwnerPawn) return;
	if (!Controller) return;

	FVector EyeLocation;
	FRotator EyeRotation;
	if (PC)
	{
		PC->GetPlayerViewPoint(EyeLocation, EyeRotation);
		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(PC);

		if (PlayerController)
		{
			PlayerController->HUDWidgetRef->PlayFireAnimation();
		}
		
	}
	else if (AC)
	{
		EyeLocation = OwnerPawn->GetActorLocation() + FVector(0, 0, 50);
		EyeRotation = OwnerPawn->GetActorRotation();
	}

	float HalfRad = FMath::DegreesToRadians(SpreadDegrees * 0.5);
	FVector ShotDirection = FMath::VRandCone(EyeRotation.Vector(), HalfRad);

	FVector TraceEnd = EyeLocation + (ShotDirection * Range);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(OwnerPawn);
	QueryParams.bTraceComplex = true;

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		EyeLocation,
		TraceEnd,
		ECC_Visibility,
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

		if (ImpactEffect)
		{
			UGameplayStatics::SpawnEmitterAtLocation(
				GetWorld(),
				ImpactEffect,
				HitResult.ImpactPoint,
				HitResult.ImpactNormal.Rotation()
			);
		}

		UE_LOG(LogTemp, Error, TEXT("Hit %s"), *HitActor->GetName());
	}
	Applyrecoil();
}



void AWeapon::StartAttack()
{
	if (IsFiring) return;
	IsFiring = true;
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
	GetWorldTimerManager().ClearTimer(TimerHandle_TimeBetweenShots);
	IsFiring = false;
	ContinuousShotCount = 0;
}

void AWeapon::Applyrecoil()
{
	if (!OwnerPawn) return;
	if (!PC) return;
	CurrentRecoilPitch = RecoilPitch;
	CurrentRecoilYaw = FMath::RandRange(-RecoilYawMax, RecoilYawMax);
}