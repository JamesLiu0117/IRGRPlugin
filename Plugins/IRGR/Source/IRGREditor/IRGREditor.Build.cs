using UnrealBuildTool;

public class IRGREditor : ModuleRules
{
    public IRGREditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Core", "CoreUObject", "Engine",
            "UnrealEd",
            "Slate", "SlateCore",
            "EditorFramework", "ToolMenus",
            "IRGR" // depends on runtime
        });
    }
}
