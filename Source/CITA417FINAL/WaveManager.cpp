#include "WaveManager.h"
#include "HealthComponent.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "TimerManager.h"

AWaveManager::AWaveManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AWaveManager::BeginPlay()
{
    Super::BeginPlay();
    if (Waves.Num() == 0 || SpawnPoints.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("WaveManager: add Waves and Spawn Points in the Details panel"));
        return;
    }
    GetWorldTimerManager().SetTimer(WaveTimer,
        FTimerDelegate::CreateUObject(this, &AWaveManager::StartWave, 0), StartDelay, false);
}

void AWaveManager::StartWave(int32 Index)
{
    if (!Waves.IsValidIndex(Index))
    {
        OnAllWavesCleared.Broadcast();
        return;
    }
    CurrentWaveIndex = Index;
    SpawnedThisWave = 0;
    bAllSpawned = false;
    GetWorldTimerManager().SetTimer(SpawnTimer, this, &AWaveManager::SpawnNextEnemy,
        Waves[Index].SpawnInterval, true, 0.f);
}

void AWaveManager::SpawnNextEnemy()
{
    if (!Waves.IsValidIndex(CurrentWaveIndex)) return;
    const FWaveDefinition& Def = Waves[CurrentWaveIndex];

    if (SpawnedThisWave >= Def.EnemyCount)
    {
        GetWorldTimerManager().ClearTimer(SpawnTimer);
        bAllSpawned = true;
        CheckWaveCleared();
        return;
    }
    ++SpawnedThisWave;

    AActor* Point = SpawnPoints[FMath::RandRange(0, SpawnPoints.Num() - 1)];
    if (!Def.EnemyClass || !Point)
    {
        UE_LOG(LogTemp, Warning, TEXT("WaveManager: wave %d is missing an EnemyClass or spawn point"), CurrentWaveIndex + 1);
        return;
    }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    APawn* Enemy = GetWorld()->SpawnActor<APawn>(Def.EnemyClass,
        FTransform(Point->GetActorRotation(), Point->GetActorLocation()), Params);
    if (!Enemy) return;

    if (UHealthComponent* Health = Enemy->FindComponentByClass<UHealthComponent>())
    {
        Health->SetMaxHealth(Def.EnemyMaxHealth);
        Health->OnDeath.AddUniqueDynamic(this, &AWaveManager::HandleEnemyDeath);
        ++AliveEnemies;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("WaveManager: %s has no HealthComponent"), *GetNameSafe(Enemy));
        Enemy->Destroy();
    }
}

void AWaveManager::HandleEnemyDeath(AActor* DeadActor)
{
    AliveEnemies = FMath::Max(0, AliveEnemies - 1);
    OnEnemyKilled.Broadcast();
    CheckWaveCleared();
}

void AWaveManager::CheckWaveCleared()
{
    if (!bAllSpawned || AliveEnemies > 0) return;

    const int32 Next = CurrentWaveIndex + 1;
    if (Waves.IsValidIndex(Next))
    {
        GetWorldTimerManager().SetTimer(WaveTimer,
            FTimerDelegate::CreateUObject(this, &AWaveManager::StartWave, Next), TimeBetweenWaves, false);
    }
    else
    {
        OnAllWavesCleared.Broadcast();
    }
}

int32 AWaveManager::GetEnemiesRemaining() const
{
    if (!Waves.IsValidIndex(CurrentWaveIndex)) return 0;
    return AliveEnemies + FMath::Max(0, Waves[CurrentWaveIndex].EnemyCount - SpawnedThisWave);
}