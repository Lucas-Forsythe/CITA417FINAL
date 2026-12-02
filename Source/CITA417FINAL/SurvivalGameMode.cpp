#include "SurvivalGameMode.h"
#include "WaveManager.h"
#include "HealthComponent.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"

void ASurvivalGameMode::BeginPlay()
{
    Super::BeginPlay();

    WaveManager = Cast<AWaveManager>(UGameplayStatics::GetActorOfClass(this, AWaveManager::StaticClass()));
    if (WaveManager)
    {
        WaveManager->OnEnemyKilled.AddUniqueDynamic(this, &ASurvivalGameMode::HandleEnemyKilled);
        WaveManager->OnAllWavesCleared.AddUniqueDynamic(this, &ASurvivalGameMode::HandleAllWavesCleared);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("SurvivalGameMode: no WaveManager placed in this level"));
    }
    GetWorldTimerManager().SetTimerForNextTick(this, &ASurvivalGameMode::BindToPlayer);
}

void ASurvivalGameMode::BindToPlayer()
{
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
        if (HUDWidgetClass)
        {
            if (UUserWidget* HUD = CreateWidget<UUserWidget>(PC, HUDWidgetClass)) HUD->AddToViewport();
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("SurvivalGameMode: HUDWidgetClass is not set"));
        }
    }

    if (APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0))
    {
        if (UHealthComponent* Health = Pawn->FindComponentByClass<UHealthComponent>())
        {
            Health->OnDeath.AddUniqueDynamic(this, &ASurvivalGameMode::HandlePlayerDeath);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("SurvivalGameMode: player has no HealthComponent"));
        }
    }
}

void ASurvivalGameMode::HandleEnemyKilled()
{
    if (Phase == EGamePhase::Playing) Score += ScorePerKill;
}

void ASurvivalGameMode::HandleAllWavesCleared() { EndGame(EGamePhase::Won); }
void ASurvivalGameMode::HandlePlayerDeath(AActor* DeadActor) { EndGame(EGamePhase::Lost); }

void ASurvivalGameMode::EndGame(EGamePhase Result)
{
    if (Phase != EGamePhase::Playing) return;   // only once
    Phase = Result;

    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        if (APawn* Pawn = PC->GetPawn()) Pawn->DisableInput(PC);
        PC->SetInputMode(FInputModeUIOnly());
        PC->bShowMouseCursor = true;
    }
}

int32 ASurvivalGameMode::GetCurrentWave() const { return WaveManager ? WaveManager->GetCurrentWave() : 0; }
int32 ASurvivalGameMode::GetTotalWaves() const { return WaveManager ? WaveManager->GetTotalWaves() : 0; }
int32 ASurvivalGameMode::GetEnemiesRemaining() const { return WaveManager ? WaveManager->GetEnemiesRemaining() : 0; }