// Copyright (c) 2025 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

using UnrealBuildTool;

public class RockGameplayEventsVisualizers : ModuleRules
{
	public RockGameplayEventsVisualizers(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"RockGameplayEvents",
				"UnrealEd"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"BlueprintGraph",
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"LevelEditor",
				"LiveCoding",
				"PlacementMode",
				"PropertyEditor",
				"Slate",
				"SlateCore",
				"ToolWidgets",
				"UnrealEd",
				"RockGameplayEventsEditor"
			}
		);
	}
}