// Copyright Epic Games, Inc. All Rights Reserved.

#include "CrisolEnemies.h"

#define LOCTEXT_NAMESPACE "FCrisolEnemiesModule"

void FCrisolEnemiesModule::StartupModule()
{
    // This code will execute after your module is loaded into memory
    UE_LOG(LogTemp, Log, TEXT("CrisolEnemies Module Started"));
}

void FCrisolEnemiesModule::ShutdownModule()
{
    // This function may be called during shutdown to clean up your module
    UE_LOG(LogTemp, Log, TEXT("CrisolEnemies Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FCrisolEnemiesModule, CrisolEnemies)
