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

// Called when the game starts or when spawned
void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	OwnerPawn = Cast<APawn>(GetOwner());
	PC = Cast<APlayerController>(OwnerPawn->GetController());
}

void AWeapon::Tick(float deltatime)
{
	Super::Tick(deltatime);

	if (!FMath::IsNearlyZero(CurrentRecoilPitch)) 
	{
		float ApplyAmount = FMath::FInterpTo(0.f, CurrentRecoilPitch,deltatime, InterpSpeed);
		if (PC)
		{
			PC->AddPitchInput(-ApplyAmount);
		}

		CurrentRecoilPitch -= ApplyAmount;
		if (FMath::IsNearlyZero(CurrentRecoilPitch))
		{
			CurrentRecoilPitch = 0.f;
		}
	}
}

void AWeapon::Fire()
{
	if (!OwnerPawn) return;
	if (!PC) return;

	FVector EyeLocation;
	FRotator EyeRotation;

	PC->GetPlayerViewPoint(EyeLocation, EyeRotation);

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
				PC,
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

void AWeapon::StartFire()
{
	Fire();
	GetWorldTimerManager().SetTimer(
		TimerHandle_TimeBetweenShots,
		this,
		&AWeapon::Fire,
		TimeBetweensShots,
		true
	);
}

void AWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_TimeBetweenShots);
	ContinuousShotCount = 0;
}

void AWeapon::Applyrecoil()
{
	
	if (!OwnerPawn) return;	
	if (!PC) return;
	CurrentRecoilPitch = RecoilPitch;
	CurrentRecoilYaw = FMath::RandRange(-RecoilYawMax, RecoilYawMax);
}


