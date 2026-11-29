using UnrealBuildTool;
public class M50LauncherPresentationEditor : ModuleRules
{
    public M50LauncherPresentationEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "UnrealEd", "EditorSubsystem", "M50LauncherPresentation" });
    }
}
