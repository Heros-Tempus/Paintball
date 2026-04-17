// Copyright 1998-2017 Epic Games, Inc. All Rights Reserved.

#include "Paintball_MillerGameMode.h"
#include "Paintball_MillerHUD.h"
#include "Paintball_MillerCharacter.h"
#include "UObject/ConstructorHelpers.h"

APaintball_MillerGameMode::APaintball_MillerGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPersonCPP/Blueprints/FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

	// use our custom HUD class
	HUDClass = APaintball_MillerHUD::StaticClass();
}
