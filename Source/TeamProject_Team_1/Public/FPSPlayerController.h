// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FPSPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class TEAMPROJECT_TEAM_1_API AFPSPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	AFPSPlayerController();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* CharacterIMC;
	

	virtual void BeginPlay() override;

};
