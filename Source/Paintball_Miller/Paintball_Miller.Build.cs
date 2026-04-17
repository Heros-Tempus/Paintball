// Copyright 1998-2017 Epic Games, Inc. All Rights Reserved.
using UnrealBuildTool;
using System.IO;

public class Paintball_Miller : ModuleRules
{
    public Paintball_Miller(ReadOnlyTargetRules Target) : base(Target)
	{
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine",
            "InputCore", "HeadMountedDisplay", "PixelShader", "ComputeShader",
            "ProceduralMeshComponent", "RuntimeMeshComponent", "RHI", "RenderCore",
            "UMG", "Slate", "SlateCore"});
        
    }
}
