// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Types/CrisolTypes.h"
#include "TerrarioGameMode.generated.h"

/**
 * ATerrarioGameMode
 *
 * Core game mode for the Terrario (Arena) environment.
 * Manages training episodes, metrics, and enemy spawning.
 */
UCLASS(minimalapi)
class ATerrarioGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ATerrarioGameMode();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Training Management
    UFUNCTION(BlueprintCallable, Category = "Training")
    void StartTrainingEpisode();

    UFUNCTION(BlueprintCallable, Category = "Training")
    void EndTrainingEpisode(bool bSuccess);

    UFUNCTION(BlueprintCallable, Category = "Training")
    void ResetEnvironment();

    // Metrics
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    FTrainingMetrics CurrentMetrics;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    bool bTrainingMode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    int32 MaxStepsPerEpisode;

protected:
    // Episode tracking
    float EpisodeStartTime;
    bool bEpisodeActive;

    // Enemy spawning
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
    int32 MaxConcurrentEnemies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
    float SpawnInterval;

    float LastSpawnTime;

    UFUNCTION()
    void SpawnEnemy();
};
