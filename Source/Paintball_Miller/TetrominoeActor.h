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

/*GAM-415 Timothy Miller <Mod 5>: Integration
I've added three new actors, TetrominoeActor, BonusCube, and RandomSpawnVolume
I've also changed the OnFire() function in the PlayerCharacter to use a linetrace like in this week's tutorial

If the linetrace hits an actor, it will first spawn a decal at the hit location

Then it will cast to the TetrominoeActor class
If the cast succeeds then targetHit() is called on the TetrominoeActor
targetHit() changes the color parameter in the TetrominoeActor's dynamic material instance to red
it also casts back to the player character to get K so that it can increase K
and have the visual representation of a timer like in the old tetrominoe actors
this is redundant, but the function is a holdover from the old tetrominoe actors
it's functional and has a minimal impact, I'll change it for week 6

The linetrace also adds to a score variable when a tetrominoe is hit, 10 + (BonusTime * 100)
It also sets a lifespan on the tetrominoe so it will dissapear 5 seconds after being hit

After casting to the TetrominoeActor class, the linetrace will cast to the BonusCube class
if the BonusCube cast succeeds then it sets BonusTime to 5.0f
BonusTime is stored on the Player Character
the BonusCube's material is set to a dynamic instance of the colorful material from this week's tutorial
The BonusCube is also given a lifespan of 5 seconds

The Player Character's tick event reduces BonusTime until it reaches 0
The TetrominoeActor tick even casts to the PlayerCharacter to use BonusTime as a panner in its dynamic material (if BonusTime is not 0)
to show that the Tetrominoes will give more points when hit

TetrominoeActor can take the shape of any of the old actors in the tetrominoe folder
Unlike the old actors, TetrominoeActor can spawn properly at runtime,
the actors in the folder will only work properly if they are placed in the engine editor
TetrominoeActor will take the shape of any tetrominoe assigned to it in the engine editor
If spawned at runtime, it will have no shape assigned and will choose one randomly

In the tick event for TetrominoeActor, the TetrominoeActor will either move or rotate
it will move either in the x or y direction for 3 seconds
then it will rotate around the x, y, or z axis for three seconds
then it will go back to moving, and so on

The BonusCube doesn't do anything on its own
It's just a cube with a static mesh and is set to simulate physics
The Bonus Effect is entirely coded on the Player Character

The last new actor is the RandomSpawnVolue
It is a box, on each tick even it creates a random value
depending on that value, it will either spawn a TetrominoeActor within its bounds or a Bonus Cube
The spawning will continue until K has reached its minimum value
It also sets a default lifespan on all the actors it spawns, 30 seconds for TetrominoeActors and 10 for BonusCubes
*/

/*GAM-415 Timothy Miller <Mod 4>: Shaders
A lot of the code for this assignment came from the tutorial
It uses the Foo plugin in the DrawUVDisToRenderTarget blueprint to draw the LensDistortionUVGeneration.usf (Named MyShader.usf) on the render target RT_00
RT_00 is part of the dynamic material MAT_RT

On every tick, the DrawUVDisToRenderTarget blueprint grabs the value k from the player character
and reduces it by -0.01 to a minimum value of -9
k is also capped at 10, but the DrawUVDisToRenderTarget blueprint does not increase it (Only the tetronimoe actors increase the value)
k is then used as k1 to update the render target
if k has reached the minimum value of -9, then the render target will stop updating
this creates a visable countdown effect on all the tetronimoes, which have been given dynamic instances of MAT_RT

k is also grabbed by the tetronimoe actors (IBlockActor, TBlockActor, LBlockActor, SBlockActor, and OBlockActor)
when hit by a projectile
The tetronimoes increase k by the value stored in ValToAddToK
ValToAddToK starts at 5, but is reduced by 0.5 each time it is added

So essentially, k acts as a timer
the timer has no visable presence outside of the materials on the tetronimoes <- I'll add a widget later
time remaining is stored in k, starts at 10, the max value is 10, and min value is -9
hitting a tetronimoe adds time to a timer, with deminishing reterns for each hit

Also, RT_00 is blended with a color parameter in MAT_RT
When a tetronimoe is hit, the color parameter for its instance of MAT_RT is changed to red
to show that it has been hit
*/
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Paintball_MillerCharacter.h"
#include "ProceduralMeshComponent.h"
#include "TetrominoeActor.generated.h"

UENUM(BlueprintType)
enum class TetrominoeShape : uint8
{
	IBlock = 1,
	LBlock = 2,
	TBlock = 3,
	SBlock = 4,
	OBlock = 5
};

UCLASS()
class PAINTBALL_MILLER_API ATetrominoeActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATetrominoeActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostActorCreated() override;
	virtual void PostLoad() override;
	virtual void GenerateBoxMesh();
	virtual void CreateBoxMesh(FVector BoxRadius, TArray <FVector> & Vertices, TArray <int32> & Triangles, TArray <FVector> & Normals, TArray <FVector2D> & UVs, TArray <FProcMeshTangent> & Tangents, TArray <FColor> & Colors);
	float ValToAddToK = 5.0;
	APaintball_MillerCharacter * character;
private:

	UPROPERTY(EditAnywhere)
		TetrominoeShape Shape;

	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh1;
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh2;
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh3;
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh4;

	UPROPERTY(EditAnywhere)
		UMaterialInterface * m_dynamicMaterial;
	UPROPERTY()
		UMaterialInstanceDynamic * m_dynamicMaterialInstance;

	UFUNCTION()
		void SetShape();

	bool Ended = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
		void SetMat(UMaterialInterface * Mat);

	UFUNCTION(BlueprintCallable)
		void TargetHit();
	
	UFUNCTION()
		void RandomTeleport(FVector Location);

	UFUNCTION()
		void move(FVector dir);
	UFUNCTION()
		void rotate(FQuat rot);

	float moveTimerMax = 3.0f;
	float moveTimer = 3.0f;

	bool MoveTrueRotateFalse = true;
	FVector moveDirection;
	FQuat rotateDirection;
	int dirToMoveIn = 0;
	int quatToRotIn = 0;
};
