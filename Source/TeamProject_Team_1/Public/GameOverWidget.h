#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidget.generated.h"


UCLASS()
class TEAMPROJECT_TEAM_1_API UGameOverWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* GameOverAnim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* GameOverSound;

	void PlayGameOverUI();
	
};
