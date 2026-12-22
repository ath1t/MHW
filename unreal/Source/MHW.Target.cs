using UnrealBuildTool;
using System.Collections.Generic;

public class MHWTarget : TargetRules
{
	public MHWTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MHW");
	}
}
