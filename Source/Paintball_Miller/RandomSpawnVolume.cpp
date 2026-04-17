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

#include "RandomSpawnVolume.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ARandomSpawnVolume::ARandomSpawnVolume()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	volume = CreateDefaultSubobject<UBoxComponent>(TEXT("Volume"));
	
}

// Called when the game starts or when spawned
void ARandomSpawnVolume::BeginPlay()
{
	Super::BeginPlay();

	//get the relevent bounds of the UBoxComponent
	SpawnOrigin = volume->Bounds.Origin;
	SpawnExtent = volume->Bounds.BoxExtent;

	//get a reference to the Player Character
	character = Cast<APaintball_MillerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	
}

// Called every frame
void ARandomSpawnVolume::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//check if the reference to the player character is valid
	if (character != nullptr)
	{
		//if (character->GetK() > -9)//only spawns anything if time is remaining in K
		if (character->GetGameState() == GameState::Playing)
		{
			int rando = FMath::RandRange(0, 1000);//get a random value

			if (rando <= 30)//30 in 1,000 chance of spawning a TetrominoeActor on each frame
			{
				ATetrominoeActor* tetrominoe = GetWorld()->SpawnActor<ATetrominoeActor>(UKismetMathLibrary::RandomPointInBoundingBox(SpawnOrigin, SpawnExtent), FRotator(FQuat(FVector(1, 0, 0), 0)));
				if (tetrominoe != nullptr)
				{//if spawn succeeded
					tetrominoe->SetMat(tetrominoeMat);//set TetrominoeActor's material
					tetrominoe->RandomTeleport(UKismetMathLibrary::RandomPointInBoundingBox(SpawnOrigin, SpawnExtent));//move TetrominoeActor to a random location
					tetrominoe->SetLifeSpan(30.0f);//set TetrominoeActor's lifespan
				}
			}
			else if (rando >= 997)//3 in 1,000 chance of spawning a BonusCube on each frame
			{
				ABonusCube* bonus = GetWorld()->SpawnActor<ABonusCube>(UKismetMathLibrary::RandomPointInBoundingBox(SpawnOrigin, SpawnExtent), FRotator(FQuat(FVector(1, 0, 0), 0)));
				if (bonus != nullptr)
				{//if spawn succeeded
					bonus->SetMat(bonusMat);//set BonusCube's material
					bonus->SetLifeSpan(10.0f);//set BonusCube's lifespan
				}
			}
		}
	}

}

