#include "CombatHUDWidget.h"
#include "SurvivalGameMode.h"
#include "HealthComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

void UCombatHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (EndPanel) EndPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (RestartButton) RestartButton->OnClicked.AddDynamic(this, &UCombatHUDWidget::OnRestartClicked);
    if (MenuButton) MenuButton->OnClicked.AddDynamic(this, &UCombatHUDWidget::OnMenuClicked);
}

void UCombatHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (const APawn* Pawn = GetOwningPlayerPawn())
    {
        if (const UHealthComponent* Health = Pawn->FindComponentByClass<UHealthComponent>())
        {
            if (HealthBar) HealthBar->SetPercent(Health->GetHealthPercent());
        }
    }

    const ASurvivalGameMode* GM = Cast<ASurvivalGameMode>(UGameplayStatics::GetGameMode(this));
    if (!GM) return;

    if (WaveText) WaveText->SetText(FText::FromString(FString::Printf(TEXT("Wave %d / %d"), GM->GetCurrentWave(), GM->GetTotalWaves())));
    if (ScoreText) ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), GM->GetScore())));
    if (EnemiesText) EnemiesText->SetText(FText::FromString(FString::Printf(TEXT("Enemies: %d"), GM->GetEnemiesRemaining())));

    if (GM->GetPhase() != EGamePhase::Playing && EndPanel && EndPanel->GetVisibility() == ESlateVisibility::Collapsed)
    {
        EndPanel->SetVisibility(ESlateVisibility::Visible);
        if (EndTitleText)
        {
            EndTitleText->SetText(FText::FromString(GM->GetPhase() == EGamePhase::Won ? TEXT("VICTORY") : TEXT("YOU DIED")));
        }
    }
}

void UCombatHUDWidget::OnRestartClicked()
{
    UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void UCombatHUDWidget::OnMenuClicked()
{
    UGameplayStatics::OpenLevel(this, TitleLevelName);
}