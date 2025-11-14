// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GuerreroCrisolGameMode.generated.h"

/**
 * AGuerreroCrisolGameMode
 *
 * Main game mode for GuerreroCrisol.
 * Manages high-level game flow and rules.
 */
UCLASS(minimalapi)
class AGuerreroCrisolGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AGuerreroCrisolGameMode();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;
};
