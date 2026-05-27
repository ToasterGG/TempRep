using UnrealBuildTool;
using System.Collections.Generic;

public class FPSArenaEditorTarget : TargetRules
{
	public FPSArenaEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.AddRange(new string[] { "FPSArena" });
	}
}
