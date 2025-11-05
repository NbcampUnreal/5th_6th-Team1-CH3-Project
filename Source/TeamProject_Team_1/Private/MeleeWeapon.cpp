// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeWeapon.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "CharacterBase.h"

// Sets default values
AMeleeWeapon::AMeleeWeapon()
{
	PrimaryActorTick.bCanEverTick = false;


	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(RootComp);

	AttackBox = CreateDefaultSubobject<UBoxComponent>(TEXT("AttackBox"));

	FirstPersonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("First Person Mesh"));
	FirstPersonMesh->SetupAttachment(RootComp);

	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	FirstPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	FirstPersonMesh->bOnlyOwnerSee = true;

	ThirdPersonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Third Person Mesh"));
	ThirdPersonMesh->SetupAttachment(RootComp);

	ThirdPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	ThirdPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::WorldSpaceRepresentation);
	ThirdPersonMesh->bOwnerNoSee = true;

	AttackBox->SetupAttachment(RootComp);
	AttackBox->SetCollisionProfileName("OverlapAllDynamic");
	AttackBox->SetGenerateOverlapEvents(true);

	AttackBox->OnComponentBeginOverlap.AddDynamic(this, &AMeleeWeapon::OnAttackOverlap);
	AttackBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMeleeWeapon::BeginPlay()
{
	Super::BeginPlay();
	Range = 100.f;
	PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	Damage = 10.f;
}

void AMeleeWeapon::StartAttack()
{
	if (bIsAttack) return;
	bIsAttack = true;
	AttackBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	ACharacterBase* Character = Cast<ACharacterBase>(GetOwner());
	if (Character) {
		if (AttackMontage)
		{
			Character->PlayMontage(AttackMontage);
		}
	}
	UAnimInstance* ThirdAnim = Character->GetMesh()->GetAnimInstance();
	if (ThirdAnim)
	{
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &AMeleeWeapon::OnAttackMontageEnded);
		ThirdAnim->Montage_SetEndDelegate(EndDelegate, AttackMontage);
	}
}

void AMeleeWeapon::StopAttack()
{
	bIsAttack = false;
	AttackBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AlreadyHitPawn.Empty();
}

void AMeleeWeapon::OnAttackOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor) return;

	TArray<AActor*> OverlappingActors;
	AttackBox->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (!Actor) continue;
		
		APawn* HitPawn = Cast<APawn>(Actor);
		if (HitPawn && !AlreadyHitPawn.Contains(HitPawn) && HitPawn == PlayerPawn)
		{
			UGameplayStatics::ApplyDamage(HitPawn, Damage, GetInstigatorController(), this, UDamageType::StaticClass());
			AlreadyHitPawn.Add(HitPawn);
			UE_LOG(LogTemp, Warning, TEXT("Hit with: %s"), *HitPawn->GetName());
		}
	}
}

void AMeleeWeapon::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != AttackMontage) return;

	if (!bInterrupted)
	{
		StopAttack();
	}
}

