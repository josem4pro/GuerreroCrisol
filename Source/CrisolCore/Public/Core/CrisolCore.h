// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * CrisolCore Module
 *
 * Core gameplay systems for GuerreroCrisol.
 * Provides base character, game mode, types, and subsystems.
 */
class FCrisolCoreModule : public IModuleInterface
{
public:
    /** IModuleInterface implementation */
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    /** Module name accessor */
    static inline FCrisolCoreModule& Get()
    {
        return FModuleManager::LoadModuleChecked<FCrisolCoreModule>("CrisolCore");
    }

    /** Check if module is loaded */
    static inline bool IsAvailable()
    {
        return FModuleManager::Get().IsModuleLoaded("CrisolCore");
    }
};
