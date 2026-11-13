// Anjiao · Game target (Development / Shipping Game). ARC-TOPOLOGY D-3.
// B-5: AnjiaoEditor (Type=Editor) is intentionally NOT listed here — editor tools never ship.
using UnrealBuildTool;

public class AnjiaoTarget : TargetRules
{
	public AnjiaoTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;

		ExtraModuleNames.AddRange(new string[]
		{
			"AnjiaoCore",
			"AnjiaoSim",
			"AnjiaoSave",
			"AnjiaoPresentation",
			"AnjiaoGame"
		});
	}
}