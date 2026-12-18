// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PFE_Fenrir_Proto : ModuleRules
{
	public PFE_Fenrir_Proto(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"PFE_Fenrir_Proto",
			"PFE_Fenrir_Proto/Variant_Platforming",
			"PFE_Fenrir_Proto/Variant_Platforming/Animation",
			"PFE_Fenrir_Proto/Variant_Combat",
			"PFE_Fenrir_Proto/Variant_Combat/AI",
			"PFE_Fenrir_Proto/Variant_Combat/Animation",
			"PFE_Fenrir_Proto/Variant_Combat/Gameplay",
			"PFE_Fenrir_Proto/Variant_Combat/Interfaces",
			"PFE_Fenrir_Proto/Variant_Combat/UI",
			"PFE_Fenrir_Proto/Variant_SideScrolling",
			"PFE_Fenrir_Proto/Variant_SideScrolling/AI",
			"PFE_Fenrir_Proto/Variant_SideScrolling/Gameplay",
			"PFE_Fenrir_Proto/Variant_SideScrolling/Interfaces",
			"PFE_Fenrir_Proto/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
