using UnrealBuildTool;
public class M50RadarRuntime : ModuleRules {
 public M50RadarRuntime(ReadOnlyTargetRules Target) : base(Target) {
 PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
 PublicDependencyModuleNames.AddRange(new[]{"Core","CoreUObject","Engine"});
 }
}
