// Copyright Epic Games, Inc. All Rights Reserved.
// GuerreroCrisol - Editor Target Configuration

using UnrealBuildTool;
using System.Collections.Generic;

public class GuerreroCrisolEditorTarget : TargetRules
{
    public GuerreroCrisolEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;

        ExtraModuleNames.AddRange(new string[]
        {
            "GuerreroCrisol",
            "CrisolCore",
            "CrisolEnemies"
        });

        // Use unique build environment to allow custom settings
        BuildEnvironment = TargetBuildEnvironment.Unique;

        // Enable extra debugging for editor
        bDebugBuildsActuallyUseDebugCRT = true;
    }
}
