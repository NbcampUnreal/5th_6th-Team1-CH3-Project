#pragma once

#include "CoreMinimal.h"
#include "GameOverWidget.h"
#include "GameFramework/PlayerController.h"
#include "FPSPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UFPSHUD;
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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UFPSHUD> HUDWidgetClass;

	UPROPERTY()
	UFPSHUD* HUDWidgetRef;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UGameOverWidget> GameOverUIClass;

	UFUNCTION(BlueprintCallable)
	void ShowGameOverUI();

	void ShowGameCompleteUI();
	void ShowLevelCompleteUI();

	virtual void BeginPlay() override;

};
