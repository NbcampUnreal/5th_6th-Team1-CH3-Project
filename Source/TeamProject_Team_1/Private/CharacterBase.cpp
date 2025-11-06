#include "CharacterBase.h"
#include "Weapon.h"
#include "Weaponbase.h"
#include "Animation/AnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

ACharacterBase::ACharacterBase()
{
	FootStepSoundAttenuation = CreateDefaultSubobject<USoundAttenuation>(TEXT("FootStepSoundAttenuation"));

	FootStepSoundAttenuation->Attenuation.bAttenuate = true;
	FootStepSoundAttenuation->Attenuation.bSpatialize = true;
	FootStepSoundAttenuation->Attenuation.AttenuationShape = EAttenuationShape::Sphere;
	FootStepSoundAttenuation->Attenuation.AttenuationShapeExtents = FVector(1500.0f);
	FootStepSoundAttenuation->Attenuation.FalloffDistance = 500.0f;

	FootStepSoundAttenuation->Attenuation.bEnableReverbSend = true;
	FootStepSoundAttenuation->Attenuation.ReverbSendMethod = EReverbSendMethod::Linear;
	FootStepSoundAttenuation->Attenuation.ManualReverbSendLevel = 0.6f;

	FootStepSoundAttenuation->Attenuation.dBAttenuationAtMax = -60.0f;
	FootStepSoundAttenuation->Attenuation.DistanceAlgorithm = EAttenuationDistanceModel::Logarithmic;
}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();

	EquipWeapon();
}

void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

float ACharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	HP -= ActualDamage;

	if (HP <= 0.f)
	{
		Die();
		UE_LOG(LogTemp, Error, TEXT("%s is Dead"), *GetName());
	}

	return ActualDamage;
}

void ACharacterBase::Die()
{
	PlayMontage(DeadMontage);
}

void ACharacterBase::AttachmentWeaponMeshes(AWeaponbase* Weapon)
{
	if (!Weapon) return;

	CurrentWeapon = Weapon;
	Weapon->SetOwner(this);
	Weapon->SetInstigator(this);

	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);

	Weapon->AttachToComponent(GetMesh(), AttachmentRule, ThirdPersonWeaponSocket);
}

void ACharacterBase::EquipWeapon()
{
	if (!WeaponClass) return;
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	CurrentWeapon = GetWorld()->SpawnActor<AWeaponbase>(WeaponClass, SpawnParams);
	AttachmentWeaponMeshes(CurrentWeapon);
}

void ACharacterBase::PlayMontage(UAnimMontage* Montage, float PlayRate)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (!Montage) return;

	if (AnimInstance->Montage_IsPlaying(Montage)) return;

	AnimInstance->Montage_Play(Montage,PlayRate);

	if (FPSMeshComp)
	{
		FPSMeshComp->GetAnimInstance()->Montage_Play(Montage,PlayRate);	
	}
}

void ACharacterBase::PlayFootStepSound()
{
	if (FootStepSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			FootStepSound,
			GetActorLocation(),
			5.0f,
			1.0f,
			0.0f,
			FootStepSoundAttenuation
		);
	}
}

void ACharacterBase::StartFootStepSound()
{
	PlayFootStepSound();

	float Interval = FMath::Clamp(200.f / GetCharacterMovement()->GetMaxSpeed(), 0.25f, 0.7f);

	GetWorldTimerManager().SetTimer(
		FootStepSoundHandle,
		this,
		&ACharacterBase::PlayFootStepSound,
		Interval,
		true
	);
}

void ACharacterBase::StopFootStepSound()
{
	GetWorldTimerManager().ClearTimer(FootStepSoundHandle);
}

void ACharacterBase::UpdateFootStepInterval()
{
	if (!GetWorld()) return;

	float Interval = FMath::Clamp(200.f / GetCharacterMovement()->GetMaxSpeed(), 0.25f, 0.7f);

	if (GetWorldTimerManager().IsTimerActive(FootStepSoundHandle))
	{
		GetWorldTimerManager().ClearTimer(FootStepSoundHandle);

		GetWorldTimerManager().SetTimer(
			FootStepSoundHandle,
			this,
			&ACharacterBase::PlayFootStepSound,
			Interval,
			true
		);
	}
}
