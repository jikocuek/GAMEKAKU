using UnrealBuildTool;
public class RealFPS : ModuleRules {
  public RealFPS(ReadOnlyTargetRules Target) : base(Target) {
    PCHUsage = PCHUsageType.UseExplicitOrSharedPCHs;
    PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore","EnhancedInput","UMG","Slate","SlateCore","AIModule","NavigationSystem"});
  }
}
