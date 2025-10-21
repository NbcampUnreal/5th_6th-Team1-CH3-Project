// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemWidget.generated.h"

class UCanvasPanel;
class USizeBox;
class UBorder;
class UImage;
//class FPSCharacter;

UCLASS()
class TEAMPROJECT_TEAM_1_API UItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	//component
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* Canvas;
	UPROPERTY(meta = (BindWidget))
	USizeBox* BackgroundSizeBox;
	UPROPERTY(meta = (BindWidget))
	UBorder* BackgroundBorder;
	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	//AFPSCharacter* CharacterRef;
	
	FVector2D Size;

	virtual void NativeConstruct() override;

	void Refresh(AActor* ItemToAdd);
};
