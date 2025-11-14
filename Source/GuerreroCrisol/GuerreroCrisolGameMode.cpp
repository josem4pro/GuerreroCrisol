// Copyright Epic Games, Inc. All Rights Reserved.

#include "GuerreroCrisolGameMode.h"
#include "UObject/ConstructorHelpers.h"

AGuerreroCrisolGameMode::AGuerreroCrisolGameMode()
{
    // Set default pawn class to our character
    // This will be replaced with CrisolCore character when available
    PrimaryActorTick.bCanEverTick = true;
}

void AGuerreroCrisolGameMode::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Log, TEXT("GuerreroCrisol GameMode: BeginPlay"));
}

void AGuerreroCrisolGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}
