// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/CrisolCore.h"

#define LOCTEXT_NAMESPACE "FCrisolCoreModule"

void FCrisolCoreModule::StartupModule()
{
    // This code will execute after your module is loaded into memory
    UE_LOG(LogTemp, Log, TEXT("CrisolCore Module Started"));
}

void FCrisolCoreModule::ShutdownModule()
{
    // This function may be called during shutdown to clean up your module
    UE_LOG(LogTemp, Log, TEXT("CrisolCore Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FCrisolCoreModule, CrisolCore)
