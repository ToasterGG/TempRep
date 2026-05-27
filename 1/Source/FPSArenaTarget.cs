using UnrealBuildTool;
using System.Collections.Generic;

public class FPSArenaTarget : TargetRules
{
	public FPSArenaTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.AddRange(new string[] { "FPSArena" });
	}
}
