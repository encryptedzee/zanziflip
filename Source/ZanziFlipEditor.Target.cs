using UnrealBuildTool;
using System.Collections.Generic;

public class ZanziFlipEditorTarget : TargetRules
{
    public ZanziFlipEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ZanziFlip");
    }
}
