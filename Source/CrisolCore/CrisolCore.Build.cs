// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CrisolCore : ModuleRules
{
    public CrisolCore(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(new string[]
        {
            "CrisolCore/Public"
        });

        PrivateIncludePaths.AddRange(new string[]
        {
            "CrisolCore/Private"
        });

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "PhysicsCore",
            "Niagara"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Slate",
            "SlateCore",
            "UMG"
        });

        // Enable optimizations
        PublicDefinitions.Add("CRISOLCORE_API=1");
    }
}
