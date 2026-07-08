// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved

using UnrealBuildTool;

public class CIEContainerTarget : TargetRules
{
	public CIEContainerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;

		ExtraModuleNames.AddRange( new[] { "CIEContainer" } );
	}
}
