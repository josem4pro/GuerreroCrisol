// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CrisolEnemies : ModuleRules
{
    public CrisolEnemies(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(new string[]
        {
            "CrisolEnemies/Public"
        });

        PrivateIncludePaths.AddRange(new string[]
        {
            "CrisolEnemies/Private"
        });

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "AIModule",
            "NavigationSystem",
            "GameplayTasks",
            "CrisolCore"  // Dependency on core module
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Slate",
            "SlateCore"
        });

        // Enable optimizations
        PublicDefinitions.Add("CRISOLENEMIES_API=1");
    }
}
