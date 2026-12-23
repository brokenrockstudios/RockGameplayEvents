// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

using UnrealBuildTool;

// Automation tests for RockGameplayEvents. UncookedOnly in the .uplugin: not built for the staged game, so CQTest never leaks into a shipped target.
public class RockGameplayEventsTests : ModuleRules
{
	public RockGameplayEventsTests(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"CQTest",
				"RockGameplayEvents",
			}
		);

		// The function dropdown's compatibility filter lives in the editor module.
		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.Add("RockGameplayEventsEditor");
		}
	}
}
