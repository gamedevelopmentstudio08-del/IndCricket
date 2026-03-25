// Copyright IndCricket. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class IndCricketEditorTarget : TargetRules
{
	public IndCricketEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("IndCricket");
	}
}
