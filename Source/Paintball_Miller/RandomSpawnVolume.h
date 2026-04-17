// Fill out your copyright notice in the Description page of Project Settings.
/*GAM-415 Timothy Miller <Mod 6>: Final

Questions required by the final rubric
A. Identify in the code when a 3D object is being displayed on the screen. [GAM-415-01]
	There are mesh generation functions in TetrominoeActor and TerrainActor which handle creating 3D objects named CreateBoxMesh() and CreateTerrainMesh()
	But code that displays a 3D object to the screen ... sounds like that's describing code in the camera actor, which the engine handles

	B. Identify in the code when a 2D texture and material are being applied to a 3D object. [GAM-415-02]
	The RandomSpawnVolume applies materials to all of the objects it spawns
	and BonusCube assigns a new material to itself when HitBonus() is called by Projectile BP

	The material applied to TetrominoeActors features the render target RT_00
	The blueprint DrawUVDistToRenderTarget draws a 2D texture to RT_00 using the Foo plugin

	The material applied to BonusCube after HitBonus() is called features render target RT_01
	the tick event in Paintball_MillerCharacter draws a different 2D texture to RT_01 using the ComputeShader and PixelShader plugins

C. Identify in the code when a shader technique is being applied to a 3D object. [GAM-415-03]
	The ComputeShader in the Tick event for Paintball_MillerCharacter uses a usf file named ComputeShaderExample.usf

Changelog
The changes I've made can be summed up as: Created a HUD widget,
Removed the linetrace in the PlayerCharacter's OnFire() event and replaced it with the original projectile,
Added a dissolve effect to the materials used by BonusCube and TetrominoeActor so they can fade away

The changes I've made specifically are as follows:
	Created a HUD widget:
		Added UMG, Slate, and SlateCore to the PublicDependencyModuleNames in the build file
		Added an enum to the player character header file to hold the state of the game
		Exposed the functions which return the score, BonusTime, K, and the game state enum to blueprints

		Created a Widget Blueprint with two progress bars bound to BonusTime and K
		Created a Textbox bound to the value of Score
		Created two buttons who's visability is bound to the game state enum, one being visable before the game starts and the other when the game ends

		Created a PlayerController class named MyPlayerController and set the game to use MyPlayerController
		In BeginPlay() on MyPlayerController, added code to create the HUD widget, add it to the viewport, and show the player's mouse cursor

		Added a click event to btn_BeginPlay in the HUD widget which changes the game state enum to Playing
		Added a click event to btn_PlayAgain in the HUD widget which reloads the current level

		Changed all places where the game checked if K reached its minimum value to instead check if the enum is set to Ended
		Changed the RandomSpawnVolume and DrawUvDisToRenderTarget to do nothing unless the game state enum is set to Playing

		Added code to the PlayerCharacter's tick to check if K has reached its minium value,
		if it has, set the enum to Ended and show the mouse so the player can click the replay button

	Removed the linetrace:
		Reverted the linetrace back to the code which spawned a Projectile BP
		Moved the code the linetrace had previously used to handle hitting
		TetrominoeActors and BonusCubes onto blueprint callable functions on said actors
		named TargetHit() and HitBonus() respectively

		Added a hit event to the Projectile BP which first spawns a decal actor attached to the hit component
		Then it casts to the player character to check if enumGameState is set to Playing
		if it is then it casts to TetrominoeActor and BonusCube
		if the hit component is TetrominoeActor it calls TargetHit() before destroying itself
		if the hit component is BonusCube it calls HitBonus() before destroying itself

	Added a Dissolve effect:
		this part of the code was adapted from this tutorial https://martiancraft.com/blog/2015/02/disintegrating-baddies/
		I used the material editor to create an opacity mask on top of the dynamic materials used by TetrominoeActor and BonusCube
		This mask uses a noise texture to hide parts of the material
		based on the value in the Dissolve Amount parameter, 0 is not masked and 1 is completely masked

		Added code to the tick event of BonusCube and TetrominoeActor to check their respective lifespans
		if their lifespan is 3 or less then the lifespan is scaled appropriatly and plugged into the Dissolve Amount parameter

		I also added a check in the tick event of BonusCube and TetrominoeActor to determine if the game has ended
		if it has, then the lifespan is set to 3 so everything dissapears shortly the game ends

	I also added a check to the tick event on the FirstPersonCharacterBP so that it will teleport to the initial spawn location
	before it hits the killz plane
*/


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "TetrominoeActor.h"
#include "BonusCube.h"
#include "Paintball_MillerCharacter.h"
#include "RandomSpawnVolume.generated.h"

UCLASS()
class PAINTBALL_MILLER_API ARandomSpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARandomSpawnVolume();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
		UBoxComponent * volume;
	UPROPERTY(EditAnywhere)
		UMaterialInterface * tetrominoeMat;
	UPROPERTY(EditAnywhere)
		UMaterialInterface * bonusMat;

	APaintball_MillerCharacter * character;
	FVector SpawnOrigin;
	FVector SpawnExtent;
	float delay = 0.5f;
};
