// Copyright Epic Games, Inc. All Rights Reserved.

#include "GameModes/TerrarioGameMode.h"
#include "Characters/TerrarioPlayerCharacter.h"
#include "UObject/ConstructorHelpers.h"

ATerrarioGameMode::ATerrarioGameMode()
{
    // Set default pawn class to our character
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/Blueprints/BP_TerrarioPlayer"));
    if (PlayerPawnBPClass.Class != nullptr)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }
    else
    {
        // Fallback to C++ class
        DefaultPawnClass = ATerrarioPlayerCharacter::StaticClass();
    }

    // Initialize training parameters
    bTrainingMode = true;
    MaxStepsPerEpisode = 10000;
    MaxConcurrentEnemies = 3;
    SpawnInterval = 5.0f;

    // Episode state
    bEpisodeActive = false;
    EpisodeStartTime = 0.0f;
    LastSpawnTime = 0.0f;

    // Enable ticking
    PrimaryActorTick.bCanEverTick = true;
}

void ATerrarioGameMode::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Log, TEXT("TerrarioGameMode: BeginPlay - Training Mode: %s"),
        bTrainingMode ? TEXT("Enabled") : TEXT("Disabled"));

    if (bTrainingMode)
    {
        StartTrainingEpisode();
    }
}

void ATerrarioGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bEpisodeActive)
    {
        return;
    }

    // Update metrics
    CurrentMetrics.StepCount++;
    CurrentMetrics.EpisodeDuration = GetWorld()->GetTimeSeconds() - EpisodeStartTime;

    // Check episode termination conditions
    if (CurrentMetrics.StepCount >= MaxStepsPerEpisode)
    {
        EndTrainingEpisode(false);
    }

    // Enemy spawning logic
    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (CurrentTime - LastSpawnTime >= SpawnInterval)
    {
        SpawnEnemy();
        LastSpawnTime = CurrentTime;
    }
}

void ATerrarioGameMode::StartTrainingEpisode()
{
    UE_LOG(LogTemp, Log, TEXT("TerrarioGameMode: Starting Episode %d"), CurrentMetrics.EpisodeNumber);

    // Reset metrics
    CurrentMetrics.StepCount = 0;
    CurrentMetrics.TotalReward = 0.0f;
    CurrentMetrics.bEpisodeComplete = false;

    // Record start time
    EpisodeStartTime = GetWorld()->GetTimeSeconds();
    bEpisodeActive = true;

    // Reset environment
    ResetEnvironment();
}

void ATerrarioGameMode::EndTrainingEpisode(bool bSuccess)
{
    if (!bEpisodeActive)
    {
        return;
    }

    bEpisodeActive = false;
    CurrentMetrics.bEpisodeComplete = true;
    CurrentMetrics.EpisodeDuration = GetWorld()->GetTimeSeconds() - EpisodeStartTime;

    UE_LOG(LogTemp, Warning, TEXT("TerrarioGameMode: Episode %d Complete - Success: %s, Steps: %d, Reward: %f, Duration: %f"),
        CurrentMetrics.EpisodeNumber,
        bSuccess ? TEXT("Yes") : TEXT("No"),
        CurrentMetrics.StepCount,
        CurrentMetrics.TotalReward,
        CurrentMetrics.EpisodeDuration);

    // Increment episode counter
    CurrentMetrics.EpisodeNumber++;

    // Auto-start next episode if in training mode
    if (bTrainingMode)
    {
        FTimerHandle TimerHandle;
        GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ATerrarioGameMode::StartTrainingEpisode, 1.0f, false);
    }
}

void ATerrarioGameMode::ResetEnvironment()
{
    UE_LOG(LogTemp, Log, TEXT("TerrarioGameMode: Resetting Environment"));

    // TODO: Reset player position
    // TODO: Clear all enemies
    // TODO: Reset arena state

    LastSpawnTime = GetWorld()->GetTimeSeconds();
}

void ATerrarioGameMode::SpawnEnemy()
{
    // TODO: Implement enemy spawning logic
    // This will be completed when CrisolEnemies module is integrated

    UE_LOG(LogTemp, Log, TEXT("TerrarioGameMode: SpawnEnemy called (not implemented)"));
}
