// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * CrisolEnemies Module
 *
 * Enemy AI, spawning, and behavior systems for GuerreroCrisol.
 */
class FCrisolEnemiesModule : public IModuleInterface
{
public:
    /** IModuleInterface implementation */
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    /** Module name accessor */
    static inline FCrisolEnemiesModule& Get()
    {
        return FModuleManager::LoadModuleChecked<FCrisolEnemiesModule>("CrisolEnemies");
    }

    /** Check if module is loaded */
    static inline bool IsAvailable()
    {
        return FModuleManager::Get().IsModuleLoaded("CrisolEnemies");
    }
};
