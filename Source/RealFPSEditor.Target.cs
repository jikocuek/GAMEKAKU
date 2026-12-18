using UnrealBuildTool;
public class RealFPSEditorTarget : TargetRules {
  public RealFPSEditorTarget(TargetInfo Target) : base(Target) {
    Type = TargetType.Editor; DefaultBuildSettings = BuildSettingsVersion.V5;
    IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
    ExtraModuleNames.Add("RealFPS");
  }
}
