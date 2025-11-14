// Copyright Epic Games, Inc. All Rights Reserved.
// GuerreroCrisol - Game Target Configuration

using UnrealBuildTool;
using System.Collections.Generic;

public class GuerreroCrisolTarget : TargetRules
{
    public GuerreroCrisolTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;

        ExtraModuleNames.AddRange(new string[]
        {
            "GuerreroCrisol",
            "CrisolCore",
            "CrisolEnemies"
        });

        // Optimizations for shipping builds
        if (Configuration == UnrealTargetConfiguration.Shipping)
        {
            bUseLoggingInShipping = false;
        }
    }
}
