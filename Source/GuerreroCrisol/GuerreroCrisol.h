// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * GuerreroCrisol - Main Game Module
 *
 * Primary module for the GuerreroCrisol project.
 * Coordinates between CrisolCore and CrisolEnemies modules.
 */
class FGuerreroCrisolModule : public IModuleInterface
{
public:
    /** IModuleInterface implementation */
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
