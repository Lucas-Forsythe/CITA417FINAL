#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CombatHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UButton;
class UWidget;

UCLASS()
class CITA417FINAL_API UCombatHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta=(BindWidget)) TObjectPtr<UProgressBar> HealthBar;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> WaveText;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> ScoreText;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> EnemiesText;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UWidget> EndPanel;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> EndTitleText;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> RestartButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> MenuButton;

	UPROPERTY(EditAnywhere, Category="Menu") FName TitleLevelName = TEXT("L_Title");

	UFUNCTION() void OnRestartClicked();
	UFUNCTION() void OnMenuClicked();
};