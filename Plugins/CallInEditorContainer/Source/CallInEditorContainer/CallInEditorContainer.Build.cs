// Copyright 2023-2026 - MegaPunk Games Inc. - All Rights Reserved

using System.IO;
using UnrealBuildTool;

public class CallInEditorContainer : ModuleRules
{
    public CallInEditorContainer(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
            });

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
            }
        );
    }
}
