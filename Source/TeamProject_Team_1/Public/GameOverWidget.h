#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidget.generated.h"

class UTextBlock;
class UVerticalBox;

UCLASS()
class TEAMPROJECT_TEAM_1_API UGameOverWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* GameOverAnim;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* LevelCompleteAnim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* GameOverSound;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_GameOver;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* GameCompleteSound;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* VB_Menu;

	UFUNCTION(BlueprintCallable)
	void OnRestartClicked();

	void PlayGameOverUI();
	void PlayGameCompleteUI();
	void PlayLevelCompleteUI();
	
};
