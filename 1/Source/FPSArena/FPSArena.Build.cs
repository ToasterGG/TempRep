using UnrealBuildTool;

public class FPSArena : ModuleRules
{
	public FPSArena(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
			"EnhancedInput",
			"GameplayTasks",
			"AIModule",
			"UMG"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
