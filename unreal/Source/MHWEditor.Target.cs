using UnrealBuildTool;
using System.Collections.Generic;

public class MHWEditorTarget : TargetRules
{
	public MHWEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MHW");
	}
}
