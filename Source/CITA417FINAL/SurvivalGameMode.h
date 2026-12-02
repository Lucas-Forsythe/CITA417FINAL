#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SurvivalGameMode.generated.h"

class AWaveManager;
class UUserWidget;

UENUM(BlueprintType)
enum class EGamePhase : uint8 { Playing, Won, Lost };

UCLASS()
class CITA417FINAL_API ASurvivalGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure) EGamePhase GetPhase() const { return Phase; }
	UFUNCTION(BlueprintPure) int32 GetScore() const { return Score; }
	int32 GetCurrentWave() const;
	int32 GetTotalWaves() const;
	int32 GetEnemiesRemaining() const;

protected:
	virtual void BeginPlay() override;
	void BindToPlayer();
	void EndGame(EGamePhase Result);

	UFUNCTION() void HandlePlayerDeath(AActor* DeadActor);
	UFUNCTION() void HandleEnemyKilled();
	UFUNCTION() void HandleAllWavesCleared();

	UPROPERTY(EditAnywhere, Category="Game") TSubclassOf<UUserWidget> HUDWidgetClass;
	UPROPERTY(EditAnywhere, Category="Game") int32 ScorePerKill = 100;

private:
	UPROPERTY() TObjectPtr<AWaveManager> WaveManager;
	EGamePhase Phase = EGamePhase::Playing;
	int32 Score = 0;
};