// Anjiao · Editor target (Development Editor). ARC-TOPOLOGY D-3, daily driver.
// Includes AnjiaoEditor (import/validation tools); that module is Type=Editor and excluded from the Game target (B-5).
using UnrealBuildTool;

public class AnjiaoEditorTarget : TargetRules
{
	public AnjiaoEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;

		ExtraModuleNames.AddRange(new string[]
		{
			"AnjiaoCore",
			"AnjiaoSim",
			"AnjiaoSave",
			"AnjiaoPresentation",
			"AnjiaoGame",
			"AnjiaoEditor"
		});
	}
}