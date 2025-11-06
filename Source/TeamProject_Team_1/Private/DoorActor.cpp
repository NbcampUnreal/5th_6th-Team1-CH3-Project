#include "DoorActor.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

ADoorActor::ADoorActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	StaticMeshComp->SetupAttachment(Root);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);
	TriggerBox->SetBoxExtent(FVector(100.f, 100.f, 200.f));
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));

	bIsOpen = false;
}

void ADoorActor::BeginPlay()
{
	Super::BeginPlay();

	ClosedRotation = GetActorRotation();
	TargetRotation = ClosedRotation;

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADoorActor::OnOverlapBegin);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ADoorActor::OnOverlapEnd);
}

void ADoorActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FRotator Current = GetActorRotation();
	SetActorRotation(FMath::RInterpTo(Current, TargetRotation, DeltaTime, OpenSpeed));
}

void ADoorActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->IsA<ACharacter>())
	{
		OpenDoor();
	}
}

void ADoorActor::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor->IsA<ACharacter>())
	{
		GetWorld()->GetTimerManager().SetTimer(CloseTimerHandle, this, &ADoorActor::CloseDoor, CloseDelay, false);
	}
}

void ADoorActor::OpenDoor()
{
	if (!bIsOpen)
	{
		TargetRotation = ClosedRotation + FRotator(0.f, OpenAngle, 0.f);
		bIsOpen = true;
	}
}

void ADoorActor::CloseDoor()
{
	if (bIsOpen)
	{
		TargetRotation = ClosedRotation;
		bIsOpen = false;
	}
}
