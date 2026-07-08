// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved

using UnrealBuildTool;

public class CIEContainerEditorTarget : TargetRules
{
	public CIEContainerEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.AddRange( new[] { "CIEContainer" } );
	}
}
