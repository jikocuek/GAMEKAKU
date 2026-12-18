using UnrealBuildTool;
public class RealFPSTarget : TargetRules {
  public RealFPSTarget(TargetInfo Target) : base(Target) {
    Type = TargetType.Game; DefaultBuildSettings = BuildSettingsVersion.V5;
    IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
    ExtraModuleNames.Add("RealFPS");
  }
}
