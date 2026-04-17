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

#include "BonusCube.h"

#include "UObject/ConstructorHelpers.h"

// Sets default values
ABonusCube::ABonusCube()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Add static mesh component to actor
	Box = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh"));
	Box->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UStaticMesh>MeshRef(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (MeshRef.Succeeded())
	{//Constructs a cube from a static mesh in the engine
		Box->SetStaticMesh(MeshRef.Object);
		Box->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
		Box->SetWorldScale3D(FVector(1.f));
		Box->SetSimulatePhysics(true);
		Box->BodyInstance.SetCollisionProfileName("PhysicsBody");
		Box->WakeRigidBody();
	}

	//creates a BoxCollision so that the projectiles can register a hit event
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	BoxCollision->SetupAttachment(Box);
	BoxCollision->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	BoxCollision->SetWorldScale3D(FVector(2.f));
	BoxCollision->SetNotifyRigidBodyCollision(true);
}

// Called when the game starts or when spawned
void ABonusCube::BeginPlay()
{
	Super::BeginPlay();
	
	character = Cast<APaintball_MillerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	//creates a dynamic instance of the material Box spawns with by default
	//so that the dissolve effect can be applied even if not hit by the player
	m_dynamicMaterialInstance = UMaterialInstanceDynamic::Create(Box->GetMaterial(0), this);
}

// Called every frame
void ABonusCube::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//if this actor's lifespan is about to end, apply the Dissolve effect
	if (this->GetLifeSpan() > 0.0f && this->GetLifeSpan() <= 3.0f)
		m_dynamicMaterialInstance->SetScalarParameterValue("Dissolve Amount", FMath::Clamp(1 - (this->GetLifeSpan() / 3.0f), 0.0f, 1.0f));

	//if bool Ended is not yet true
	if (!Ended)
		if (character != nullptr)
			if (character->GetGameState() == GameState::Ended)//check if the game has ended
			{//Set short lifespan on this actor so the dissolve effect can do its thing
				//and set bool Ended to true
				this->SetLifeSpan(3.0f);
				Ended = true;
			}
}

//Called by the Projectile BP
void ABonusCube::HitBonus()
{
	if (character != nullptr)
	{//Applies the BonusMat to this BonusCube and activates the Bonus effect
		SetMat(character->ReturnBonusMAT());
		character->AddToBonusTime(5.0f);
		this->SetLifeSpan(3.0f);
	}
}

//Called by the RandomSpawnVolume and BonusCube
void ABonusCube::SetMat(UMaterialInterface * Mat)
{//Applies the passed material to the BonusCube
	m_dynamicMaterialInstance = UMaterialInstanceDynamic::Create(Mat, this);
	Box->SetMaterial(0, m_dynamicMaterialInstance);
}

