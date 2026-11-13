// AnjiaoSim · implementations of the 11 logic modules + ARC-RNG / damage pipeline (the ONLY implementation site).
// ADR-S-0002 结论2 + ARC-TOPOLOGY B-2: depends on AnjiaoCore/Engine/NavigationSystem.
// MUST NOT depend on Slate/SlateCore/UMG/EnhancedInput — the simulation layer never knows UI exists.
using UnrealBuildTool;

public class AnjiaoSim : ModuleRules
{
	public AnjiaoSim(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"AnjiaoCore",
			"NavigationSystem"
		});
	}
}