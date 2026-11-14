// AnjiaoSim · implementations of the 11 logic modules + ARC-RNG / damage pipeline (the ONLY implementation site).
// ADR-S-0002 结论2 + ARC-TOPOLOGY B-2: depends on AnjiaoCore/Engine/NavigationSystem.
// MUST NOT depend on Slate/SlateCore/UMG/EnhancedInput — the simulation layer never knows UI exists.
// C7：AnjiaoSave 依赖单向合规（Sim→Save→Core；B-3 约束 Save 只依赖 Core，不受影响）——
//      C7 自动化测试在 Sim 侧需直构 Save 会话/桥夹具；生产 Sim 代码不 include Save 头（桥接口在 Core）。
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
			"AnjiaoSave",
			"NavigationSystem"
		});
	}
}