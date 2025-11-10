// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TeamProject_Team_1 : ModuleRules
{
	public TeamProject_Team_1(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput", 
			"UMG",
			"AIModule",
			"NavigationSystem",
			"GameplayTasks",
			"Slate",
			"SlateCore",
			"AssetRegistry"
		});


		PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}
