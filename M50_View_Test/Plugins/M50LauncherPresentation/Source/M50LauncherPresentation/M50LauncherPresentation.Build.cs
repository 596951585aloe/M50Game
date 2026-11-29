using UnrealBuildTool;
public class M50LauncherPresentation : ModuleRules
{
    public M50LauncherPresentation(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "DeveloperSettings" });
        PrivateDependencyModuleNames.AddRange(new[] { "UMG", "Slate", "SlateCore" });
    }
}
