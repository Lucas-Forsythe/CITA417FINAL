#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WaveManager.generated.h"

class APawn;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWaveEvent);

USTRUCT(BlueprintType)
struct FWaveDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) TSubclassOf<APawn> EnemyClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1")) int32 EnemyCount = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0.1")) float SpawnInterval = 2.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1")) float EnemyMaxHealth = 100.f;
};

UCLASS()
class CITA417FINAL_API AWaveManager : public AActor
{
	GENERATED_BODY()

public:
	AWaveManager();

	UPROPERTY(BlueprintAssignable) FOnWaveEvent OnEnemyKilled;
	UPROPERTY(BlueprintAssignable) FOnWaveEvent OnAllWavesCleared;

	int32 GetCurrentWave() const { return FMath::Max(CurrentWaveIndex + 1, 0); }
	int32 GetTotalWaves() const { return Waves.Num(); }
	int32 GetEnemiesRemaining() const;

protected:
	virtual void BeginPlay() override;

	void StartWave(int32 Index);
	void SpawnNextEnemy();
	void CheckWaveCleared();
	UFUNCTION() void HandleEnemyDeath(AActor* DeadActor);

	UPROPERTY(EditAnywhere, Category="Waves") TArray<FWaveDefinition> Waves;
	UPROPERTY(EditInstanceOnly, Category="Waves") TArray<TObjectPtr<AActor>> SpawnPoints;
	UPROPERTY(EditAnywhere, Category="Waves", meta=(ClampMin="0")) float StartDelay = 3.f;
	UPROPERTY(EditAnywhere, Category="Waves", meta=(ClampMin="0")) float TimeBetweenWaves = 5.f;

private:
	int32 CurrentWaveIndex = -1;
	int32 SpawnedThisWave = 0;
	int32 AliveEnemies = 0;
	bool bAllSpawned = false;
	FTimerHandle SpawnTimer;
	FTimerHandle WaveTimer;
};