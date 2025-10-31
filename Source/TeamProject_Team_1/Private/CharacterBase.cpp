#include "CharacterBase.h"
#include "Weapon.h"
#include "Weaponbase.h"
#include "Animation/AnimInstance.h"

ACharacterBase::ACharacterBase()
{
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


