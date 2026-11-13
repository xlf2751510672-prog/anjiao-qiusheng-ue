// AnjiaoSave · MOD-SAV: RUN-* <-> save file, version + migration (INV-07).
// ADR-S-0002 结论2 + ARC-TOPOLOGY B-3: depends ONLY on AnjiaoCore (+engine). MUST NOT depend on AnjiaoSim —
// the save layer knows data shapes, never system implementations.
using UnrealBuildTool;

public class AnjiaoSave : ModuleRules
{
	public AnjiaoSave(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"AnjiaoCore"
		});
	}
}