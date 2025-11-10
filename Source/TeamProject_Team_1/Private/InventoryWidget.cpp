#include "InventoryWidget.h"
#include "PlayerCharacter.h"
#include "InventoryComponent.h"
#include "InventoryGridWidget.h"
#include "ItemWidget.h"
#include "FPSItemBase.h"
#include "FPSPlayerController.h"
#include "FPSGameState.h"
#include "NotificationType.h"
#include "FPSHUD.h"
#include "Blueprint/DragDropOperation.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CharacterRef = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	CharacterRef->InventoryComponent->SetInventoryWidget(this);

	Button_Drop->OnClicked.AddDynamic(this, &UInventoryWidget::OnDropButtonClicked);
	Button_Use->OnClicked.AddDynamic(this, &UInventoryWidget::OnUseButtonClicked);
	Button_Sell->OnClicked.AddDynamic(this, &UInventoryWidget::OnSellButtonClicked);

	UpdateWeightUI();
}

FReply UInventoryWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

bool UInventoryWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (InOperation->Payload)
	{
		FRotator SpawnRotation = CharacterRef->GetActorRotation();

		UWorld* World = CharacterRef ? CharacterRef->GetWorld() : GetWorld();
		if (!World) return false;

		AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(CharacterRef->GetController());
		if (!PlayerController) return false;

		FRotator HorizontalRotation(0.f, PlayerController->GetControlRotation().Yaw, 0.f);

		FVector Forward = CharacterRef->GetActorForwardVector();
		FVector StartLocation = CharacterRef->GetActorLocation() + Forward * 300.f;
		FVector SpawnLocation = StartLocation;

		FVector End = StartLocation - FVector(0.f, 0.f, 500.f);

		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(CharacterRef);

		bool bHit = World->LineTraceSingleByChannel(
			HitResult,
			StartLocation,
			End,
			ECC_Visibility,
			Params
		);

		if (bHit)
		{
			SpawnLocation = HitResult.Location + FVector(0.f, 0.f, 5.f);
		}

		float RandomAngle = FMath::RandRange(0.f, 2 * PI);
		float RandomDistance = FMath::RandRange(0.f, 100.f);
		FVector Offset(FMath::Cos(RandomAngle) * RandomDistance, FMath::Sin(RandomAngle) * RandomDistance, 0.f);
		FVector RotatedOffset = HorizontalRotation.RotateVector(Offset);
		SpawnLocation += RotatedOffset;

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		
		SpawnedItem = World->SpawnActor<AFPSItemBase>(InOperation->Payload->GetClass(), SpawnLocation, SpawnRotation, SpawnParams);

		Vertical_ItemData->SetVisibility(ESlateVisibility::Hidden);

		return true;
	}
	else
	{
		return false;
	}
}

void UInventoryWidget::OnDropButtonClicked()
{
	if (!SelectedItem || !CharacterRef) return;

	UWorld* World = GetWorld();
	if (!World) return;

	CharacterRef->InventoryComponent->RemoveItem(SelectedItem);

	Vertical_ItemData->SetVisibility(ESlateVisibility::Hidden);

	AFPSPlayerController* PlayerController = Cast<AFPSPlayerController>(CharacterRef->GetController());
	if (!PlayerController) return;

	FVector Forward = CharacterRef->GetActorForwardVector();
	FVector StartLocation = CharacterRef->GetActorLocation() + Forward * 200.f;

	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(CharacterRef);
	FVector End = StartLocation - FVector(0, 0, 500.f);
	bool bHit = World->LineTraceSingleByChannel(HitResult, StartLocation, End, ECC_Visibility, Params);

	FVector SpawnLocation = bHit ? HitResult.Location + FVector(0, 0, 5.f) : StartLocation;
	FRotator SpawnRotation = CharacterRef->GetActorRotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	SpawnedItem = World->SpawnActor<AFPSItemBase>(SelectedItem->GetClass(), SpawnLocation, SpawnRotation, SpawnParams);
	if (SpawnedItem)
	{
		SpawnedItem->ItemData = SelectedItem->ItemData;
	}

	UInventoryGridWidget* Grid = CharacterRef->InventoryComponent->InventoryGridWidgetRef;
	if (Grid)
	{
		for (int32 i = 0; i < Grid->GridCanvas->GetChildrenCount(); ++i)
		{
			if (UItemWidget* IW = Cast<UItemWidget>(Grid->GridCanvas->GetChildAt(i)))
			{
				if (IW->Item == SelectedItem)
				{
					IW->RemoveFromParent();
					break;
				}
			}
		}
	}

	SelectedItem = nullptr;
}

void UInventoryWidget::OnUseButtonClicked()
{
	if (!SelectedItem || !SelectedItem->ItemData.bCanUse || !CharacterRef) return;

	SelectedItem->UseItem(CharacterRef);

	CharacterRef->PlayerControllerRef->HUDWidgetRef->ShowItemNotification(SelectedItem, ENotificationType::Use);

	CharacterRef->InventoryComponent->RemoveItem(SelectedItem);

	Vertical_ItemData->SetVisibility(ESlateVisibility::Hidden);

	UInventoryGridWidget* Grid = CharacterRef->InventoryComponent->InventoryGridWidgetRef;
	if (Grid)
	{
		for (int32 i = 0; i < Grid->GridCanvas->GetChildrenCount(); ++i)
		{
			if (UItemWidget* IW = Cast<UItemWidget>(Grid->GridCanvas->GetChildAt(i)))
			{
				if (IW->Item == SelectedItem)
				{
					IW->RemoveFromParent();
					break;
				}
			}
		}
	}

	SelectedItem = nullptr;
}

void UInventoryWidget::OnSellButtonClicked()
{
	if (!SelectedItem || !CharacterRef->bIsInShopArea || !CharacterRef) return;

	int32 Price = SelectedItem->ItemData.Price;

	CharacterRef->AddMoney(Price);

	AFPSGameState* GameState = GetWorld() ? GetWorld()->GetGameState<AFPSGameState>() : nullptr;
	if (GameState)
	{
		GameState->AddToMoney(Price);
	}

	CharacterRef->PlayerControllerRef->HUDWidgetRef->PlaySellSound();

	CharacterRef->PlayerControllerRef->HUDWidgetRef->ShowItemNotification(SelectedItem, ENotificationType::Sell);

	CharacterRef->InventoryComponent->RemoveItem(SelectedItem);

	Vertical_ItemData->SetVisibility(ESlateVisibility::Hidden);

	UInventoryGridWidget* Grid = CharacterRef->InventoryComponent->InventoryGridWidgetRef;
	if (Grid)
	{
		for (int32 i = 0; i < Grid->GridCanvas->GetChildrenCount(); ++i)
		{
			if (UItemWidget* IW = Cast<UItemWidget>(Grid->GridCanvas->GetChildAt(i)))
			{
				if (IW->Item == SelectedItem)
				{
					IW->RemoveFromParent();
					break;
				}
			}
		}
	}

	SelectedItem = nullptr;
}

void UInventoryWidget::HandleItemClicked(AFPSItemBase* ClickedItem)
{
	if (!ClickedItem) return;

	SelectedItem = ClickedItem;

	UInventoryGridWidget* Grid = CharacterRef->InventoryComponent->InventoryGridWidgetRef;

	for (int32 i = 0; i < Grid->GridCanvas->GetChildrenCount(); ++i)
	{
		if (UItemWidget* IW = Cast<UItemWidget>(Grid->GridCanvas->GetChildAt(i)))
		{
			IW->SetSelected(IW->Item == ClickedItem);
		}
	}

	Vertical_ItemData->SetVisibility(ESlateVisibility::Visible);

	Text_ItemID->SetText(FText::FromName(ClickedItem->ItemData.ItemID));
	Text_ItemDescription->SetText(ClickedItem->ItemData.Description);
	Text_Price->SetText(FText::Format(FText::FromString(TEXT("Price: {0}")), FText::AsNumber(ClickedItem->ItemData.Price)));
	Text_ItemWeight->SetText(FText::Format(FText::FromString(TEXT("Weight: {0}Kg")), FText::AsNumber(ClickedItem->ItemData.Weight)));

	Button_Drop->SetVisibility(ESlateVisibility::Visible);

	if (ClickedItem->ItemData.bCanUse)
	{
		Button_Use->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		Button_Use->SetVisibility(ESlateVisibility::Hidden);
	}

	Button_Sell->SetVisibility(ESlateVisibility::Hidden);

	//character in shop area
	if (CharacterRef->bIsInShopArea)
	{
		Button_Sell->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		Button_Sell->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UInventoryWidget::UpdateWeightUI()
{
	float CurrentWeight = CharacterRef->InventoryComponent->CurrentWeight;
	float MaxWeight = CharacterRef->InventoryComponent->MaxWeight;
	float Ratio = CurrentWeight / MaxWeight;

	FNumberFormattingOptions NumberFormat;
	NumberFormat.MaximumFractionalDigits = 1; //소수점 첫째자리까지
	NumberFormat.MinimumFractionalDigits = 1;

	Text_CurrentWeight->SetText(FText::Format(FText::FromString(TEXT("{0}/{1}Kg")), FText::AsNumber(CurrentWeight, &NumberFormat), FText::AsNumber(MaxWeight, &NumberFormat)));
	ProgressBar_Weight->SetPercent(Ratio);

	if (Ratio >= 0.8f)
	{
		ProgressBar_Weight->SetFillColorAndOpacity(FLinearColor::Red);
	}
	else if (Ratio >= 0.3f)
	{
		ProgressBar_Weight->SetFillColorAndOpacity(FLinearColor::Yellow);
	}
	else
	{
		ProgressBar_Weight->SetFillColorAndOpacity(FLinearColor::Green);
	}
}