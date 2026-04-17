// Copyright 1998-2017 Epic Games, Inc. All Rights Reserved.

#pragma once 

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Paintball_MillerHUD.generated.h"

UCLASS()
class APaintball_MillerHUD : public AHUD
{
	GENERATED_BODY()

public:
	APaintball_MillerHUD();

	/** Primary draw call for the HUD */
	virtual void DrawHUD() override;


private:
	/** Crosshair asset pointer */
	class UTexture2D* CrosshairTex;
};

