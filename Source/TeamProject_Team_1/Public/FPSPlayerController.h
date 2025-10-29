#pragma once

#include "CoreMinimal.h"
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

	virtual void BeginPlay() override;

};
