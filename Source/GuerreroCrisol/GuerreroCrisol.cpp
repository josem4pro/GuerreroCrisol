// Copyright Epic Games, Inc. All Rights Reserved.

#include "GuerreroCrisol.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FGuerreroCrisolModule, GuerreroCrisol, "GuerreroCrisol");

void FGuerreroCrisolModule::StartupModule()
{
    // This code will execute after your module is loaded into memory
    UE_LOG(LogTemp, Log, TEXT("GuerreroCrisol Module Started"));
}

void FGuerreroCrisolModule::ShutdownModule()
{
    // This function may be called during shutdown to clean up your module
    UE_LOG(LogTemp, Log, TEXT("GuerreroCrisol Module Shutdown"));
}
