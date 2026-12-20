using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectVelocityWorldTourTarget : TargetRules
{
    public ProjectVelocityWorldTourTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("ProjectVelocityWorldTour");
    }
}
