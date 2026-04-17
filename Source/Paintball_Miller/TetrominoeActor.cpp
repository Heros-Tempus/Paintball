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

k is also grabbed by the tetronimoe actors (TetrominoeActor, TBlockActor, LBlockActor, SBlockActor, and OBlockActor)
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
#include "TetrominoeActor.h"
#include "Engine.h"

// Sets default values
ATetrominoeActor::ATetrominoeActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	//Create four procedural mesh components to build the tetronimoe (only attatches the mesh component to the actor, does not generate the mesh)
	mesh1 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh1"));
	mesh2 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh2"));
	mesh3 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh3"));
	mesh4 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh4"));

	mesh2->AttachToComponent(mesh1, FAttachmentTransformRules::KeepRelativeTransform);
	mesh3->AttachToComponent(mesh1, FAttachmentTransformRules::KeepRelativeTransform);
	mesh4->AttachToComponent(mesh1, FAttachmentTransformRules::KeepRelativeTransform);
	
}

// Called when the game starts or when spawned
void ATetrominoeActor::BeginPlay()
{
	Super::BeginPlay();

	SetShape();
	//creates a reference to the player
	character = Cast<APaintball_MillerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

}

// Called every frame
void ATetrominoeActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//if bool Ended is not yet true
	if (!Ended)
		if (character != nullptr)
			if (character->GetGameState() == GameState::Ended)//check if the game has ended
			{//Set short lifespan on this actor so the dissolve effect can do its thing
				//and set bool Ended to true
				this->SetLifeSpan(3.0f);
				Ended = true;
			}

	//check if the BonusTime is active, and set the panner if it is
	if (character != nullptr)
		if (character->returnBonusTime() > 0)
			m_dynamicMaterialInstance->SetVectorParameterValue("Panner", FLinearColor(character->returnBonusTime()/3, character->returnBonusTime() / 3, character->returnBonusTime() / 3));
	
	//if this actor's lifespan is about to end, apply the Dissolve effect
	if (this->GetLifeSpan() > 0.0f && this->GetLifeSpan() <= 3.0f)
		m_dynamicMaterialInstance->SetScalarParameterValue("Dissolve Amount", FMath::Clamp(1-(this->GetLifeSpan() / 3.0f), 0.0f, 1.0f));
	
	if (moveTimer > 0)
	{//if there is time remaining in the current maneuver
		moveTimer = moveTimer - DeltaTime;//reduce time remaining in the maneuver
		
		if (MoveTrueRotateFalse)//check which maneuver is being performed
		{//if currently set to move, then check which direction is chosen
			switch (dirToMoveIn)
			{//set moveDirection to a unit vector of the direction to move in
			case 0:
				moveDirection = FVector(1,0,0);
				break;
			case 1:
				moveDirection = FVector(-1, 0, 0);
				break;
			case 2:
				moveDirection = FVector(0, 1, 0);
				break;
			case 3:
				moveDirection = FVector(0, -1, 0);
				break;
			}
			move(moveDirection);
		}
		else
		{//if currently rotating, check which Quat it chose to rotate in
			switch (quatToRotIn)
			{//set rotateDirection to a suitibly small rotation about its chosen axis in its chosen direction
			case 0:
				rotateDirection = FQuat(FVector(1, 0, 0), PI / 125);
				break;
			case 1:
				rotateDirection = FQuat(FVector(1, 0, 0), -PI / 125);
				break;
			case 2:
				rotateDirection = FQuat(FVector(0, 1, 0), PI / 125);
				break;
			case 3:
				rotateDirection = FQuat(FVector(0, 1, 0), -PI / 125);
				break;
			case 4:
				rotateDirection = FQuat(FVector(0, 0, 1), PI / 125);
				break;
			case 5:
				rotateDirection = FQuat(FVector(0, 0, 1), -PI / 125);
				break;
			}
			rotate(rotateDirection);
		}
	}
	else
	{//if the current maneuver has ended
		MoveTrueRotateFalse = !MoveTrueRotateFalse;//swap to the other type of maneuver
		dirToMoveIn = FMath::RandRange(0, 3);//choose a random direction to move in
		quatToRotIn = FMath::RandRange(0, 5);//choose a random quat to rotate around
		moveTimer = moveTimerMax;//reset timer
	}
}

void ATetrominoeActor::SetShape()
{
	//if not shaped in PostActorCreated then it is shaped here
	//defaulting to a random block if nothing is set
	FVector local1 = mesh1->GetComponentLocation();
	FVector local2 = mesh2->GetComponentLocation();
	FVector local3 = mesh3->GetComponentLocation();
	FVector local4 = mesh4->GetComponentLocation();
	if ((local1 == local2) && (local1 == local3) && (local1 == local4))
	{
		switch (Shape)
		{
		case TetrominoeShape::IBlock:
			//Positions the four meshes into an I block
			mesh1->AddRelativeLocation(FVector(0, 0, 0));
			mesh2->AddRelativeLocation(FVector(100, 0, 0));
			mesh3->AddRelativeLocation(FVector(200, 0, 0));
			mesh4->AddRelativeLocation(FVector(300, 0, 0));
			break;
		case TetrominoeShape::LBlock:
			//Positions the four meshes into an L block
			mesh1->AddRelativeLocation(FVector(0, 0, 0));
			mesh2->AddRelativeLocation(FVector(100, 0, 0));
			mesh3->AddRelativeLocation(FVector(200, 0, 0));
			mesh4->AddRelativeLocation(FVector(200, 100, 0));
			break;
		case TetrominoeShape::TBlock:
			//Positions the four meshes into a T block
			mesh1->AddRelativeLocation(FVector(0, 0, 0));
			mesh2->AddRelativeLocation(FVector(100, 0, 0));
			mesh3->AddRelativeLocation(FVector(100, 100, 0));
			mesh4->AddRelativeLocation(FVector(200, 0, 0));
			break;
		case TetrominoeShape::SBlock:
			//Positions the four meshes into an S block
			mesh1->AddRelativeLocation(FVector(0, 0, 0));
			mesh2->AddRelativeLocation(FVector(100, 0, 0));
			mesh3->AddRelativeLocation(FVector(100, 100, 0));
			mesh4->AddRelativeLocation(FVector(200, 100, 0));
			break;
		case TetrominoeShape::OBlock:
			//Positions the four meshes into an O block
			mesh1->AddRelativeLocation(FVector(0, 0, 0));
			mesh2->AddRelativeLocation(FVector(100, 0, 0));
			mesh3->AddRelativeLocation(FVector(100, 100, 0));
			mesh4->AddRelativeLocation(FVector(0, 100, 0));
			break;
		default://defaults to a random block
			int rando = FMath::RandRange(1, 5);
			switch (rando)
			{
			case 1:
				//Positions the four meshes into an I block
				mesh1->AddRelativeLocation(FVector(0, 0, 0));
				mesh2->AddRelativeLocation(FVector(100, 0, 0));
				mesh3->AddRelativeLocation(FVector(200, 0, 0));
				mesh4->AddRelativeLocation(FVector(300, 0, 0));
				break;
			case 2:
				//Positions the four meshes into an L block
				mesh1->AddRelativeLocation(FVector(0, 0, 0));
				mesh2->AddRelativeLocation(FVector(100, 0, 0));
				mesh3->AddRelativeLocation(FVector(200, 0, 0));
				mesh4->AddRelativeLocation(FVector(200, 100, 0));
				break;
			case 3:
				//Positions the four meshes into a T block
				mesh1->AddRelativeLocation(FVector(0, 0, 0));
				mesh2->AddRelativeLocation(FVector(100, 0, 0));
				mesh3->AddRelativeLocation(FVector(100, 100, 0));
				mesh4->AddRelativeLocation(FVector(200, 0, 0));
				break;
			case 4:
				//Positions the four meshes into an S block
				mesh1->AddRelativeLocation(FVector(0, 0, 0));
				mesh2->AddRelativeLocation(FVector(100, 0, 0));
				mesh3->AddRelativeLocation(FVector(100, 100, 0));
				mesh4->AddRelativeLocation(FVector(200, 100, 0));
				break;
			case 5:
				//Positions the four meshes into an O block
				mesh1->AddRelativeLocation(FVector(0, 0, 0));
				mesh2->AddRelativeLocation(FVector(100, 0, 0));
				mesh3->AddRelativeLocation(FVector(100, 100, 0));
				mesh4->AddRelativeLocation(FVector(0, 100, 0));
				break;
			}
		}
	}
}

void ATetrominoeActor::SetMat(UMaterialInterface * Mat)
{	
	//creates a dynamic instance of the material passed to this function and assigns the dynamic material instance to all of the meshes
	m_dynamicMaterialInstance = UMaterialInstanceDynamic::Create(Mat, this);
	mesh1->SetMaterial(0, m_dynamicMaterialInstance);
	mesh2->SetMaterial(0, m_dynamicMaterialInstance);
	mesh3->SetMaterial(0, m_dynamicMaterialInstance);
	mesh4->SetMaterial(0, m_dynamicMaterialInstance);
}

//Called by the Projectile BP
void ATetrominoeActor::TargetHit()
{
	APaintball_MillerCharacter * character = Cast<APaintball_MillerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (character != nullptr)
	{//cast to the player character to modify the value of k used by the global shader
		character->AddToK(ValToAddToK);
		ValToAddToK = FMath::Clamp((ValToAddToK / 2), 0.01f, 10.0f);
		character->AddToScore(10.0f);
	}

	//get the current color
	FLinearColor color;
	m_dynamicMaterialInstance->GetVectorParameterValue("Color", color);

	//check the current color indicates a hit
	if (color != FLinearColor(1, 0, 0))
	{
		//set color to red to indicate a hit
		m_dynamicMaterialInstance->SetVectorParameterValue("Color", FLinearColor(1, 0, 0));
		//set lifespan so this actor will dissapear
		this->SetLifeSpan(3.0f);
	}
}

void ATetrominoeActor::RandomTeleport(FVector Location)
{//needed by RandomSpawnVolume because it keeps jumping to FVector(0,0,0) when spawned
	//(I probably made a mistake somewhere in the constructor)
	mesh1->SetRelativeLocation(Location * 1.5);
}

void ATetrominoeActor::move(FVector dir)
{//called by TetronimoeActor's tick to move
	mesh1->AddRelativeLocation(dir);
}

void ATetrominoeActor::rotate(FQuat rot)
{//called by TetronimoeActor's tick to rotate
	mesh1->AddRelativeRotation(rot);
}

void ATetrominoeActor::PostActorCreated()
{
	Super::PostActorCreated();
	GenerateBoxMesh();

	//sets the initial position of the meshes and box components
	//the actor will be reshaped in the BeginPlay() function
	//taking on the shape set in the Shape enum
	//defaulting to an I block if nothing is set
	mesh1->SetRelativeLocation(FVector(0, 0, 0));
	mesh2->SetRelativeLocation(FVector(0, 0, 0));
	mesh3->SetRelativeLocation(FVector(0, 0, 0));
	mesh4->SetRelativeLocation(FVector(0, 0, 0));
	
}

// This is called when actor is already in level and map is opened. 
void ATetrominoeActor::PostLoad() {
	Super::PostLoad();
	GenerateBoxMesh();
}

void ATetrominoeActor::GenerateBoxMesh() {
	TArray < FVector > Vertices;
	TArray < FVector > Normals;
	TArray < FProcMeshTangent > Tangents;
	TArray < FVector2D > TextureCoordinates;
	TArray < int32 > Triangles;
	TArray < FColor > Colors;
	CreateBoxMesh(FVector(50, 50, 50), Vertices, Triangles, Normals, TextureCoordinates, Tangents, Colors); // Create the mesh section, specifying collision.  
	
	//generates four identical cube meshes
	mesh1->CreateMeshSection(0, Vertices, Triangles, Normals, TextureCoordinates, Colors, Tangents, true);
	mesh2->CreateMeshSection(0, Vertices, Triangles, Normals, TextureCoordinates, Colors, Tangents, true);
	mesh3->CreateMeshSection(0, Vertices, Triangles, Normals, TextureCoordinates, Colors, Tangents, true);
	mesh4->CreateMeshSection(0, Vertices, Triangles, Normals, TextureCoordinates, Colors, Tangents, true);
}
void ATetrominoeActor::CreateBoxMesh(FVector BoxRadius, TArray < FVector > & Vertices, TArray < int32 > & Triangles, TArray < FVector > & Normals, TArray < FVector2D > & UVs, TArray < FProcMeshTangent > & Tangents, TArray < FColor > & Colors) {
	
	FVector BoxVerts[8];//8 Verts defining the corners of the box
	BoxVerts[0] = FVector(-BoxRadius.X, BoxRadius.Y, BoxRadius.Z);
	BoxVerts[1] = FVector(BoxRadius.X, BoxRadius.Y, BoxRadius.Z);
	BoxVerts[2] = FVector(BoxRadius.X, -BoxRadius.Y, BoxRadius.Z);
	BoxVerts[3] = FVector(-BoxRadius.X, -BoxRadius.Y, BoxRadius.Z);
	BoxVerts[4] = FVector(-BoxRadius.X, BoxRadius.Y, -BoxRadius.Z);
	BoxVerts[5] = FVector(BoxRadius.X, BoxRadius.Y, -BoxRadius.Z);
	BoxVerts[6] = FVector(BoxRadius.X, -BoxRadius.Y, -BoxRadius.Z);
	BoxVerts[7] = FVector(-BoxRadius.X, -BoxRadius.Y, -BoxRadius.Z); 

	
	//6 faces x 4 verts per face 
	const int32 NumVerts = 24; 

	//Assign Colors to the verts
	Colors.Reset();
	Colors.AddUninitialized(NumVerts);
	for (int i = 0; i < NumVerts / 3; i++) {
		Colors[i * 3] = FColor(255, 0, 0);
		Colors[i * 3 + 1] = FColor(0, 255, 0);
		Colors[i * 3 + 2] = FColor(0, 0, 255);
	}

	//clear out the tArrays Triangles, Verticies, Normals, and Tangents
	Triangles.Reset();
	Vertices.Reset();
	Vertices.AddUninitialized(NumVerts);
	Normals.Reset();
	Normals.AddUninitialized(NumVerts);
	Tangents.Reset();
	Tangents.AddUninitialized(NumVerts);

	//Generates the verticies, triangles, normals, and tangents for the first face of the cube
	Vertices[0] = BoxVerts[0];
	Vertices[1] = BoxVerts[1];
	Vertices[2] = BoxVerts[2];
	Vertices[3] = BoxVerts[3];
	Triangles.Add(0);
	Triangles.Add(1);
	Triangles.Add(3);
	Triangles.Add(1);
	Triangles.Add(2);
	Triangles.Add(3);
	Normals[0] = Normals[1] = Normals[2] = Normals[3] = FVector(0, 0, 1);
	Tangents[0] = Tangents[1] = Tangents[2] = Tangents[3] = FProcMeshTangent(0.f, -1.f, 0.f);

	//Generates the verticies, triangles, normals, and tangents for the second face of the cube
	Vertices[4] = BoxVerts[4];
	Vertices[5] = BoxVerts[0];
	Vertices[6] = BoxVerts[3];
	Vertices[7] = BoxVerts[7];
	Triangles.Add(4);
	Triangles.Add(5);
	Triangles.Add(7);
	Triangles.Add(5);
	Triangles.Add(6);
	Triangles.Add(7);
	Normals[4] = Normals[5] = Normals[6] = Normals[7] = FVector(-1, 0, 0);
	Tangents[4] = Tangents[5] = Tangents[6] = Tangents[7] = FProcMeshTangent(0.f, -1.f, 0.f);

	//Generates the verticies, triangles, normals, and tangents for the third face of the cube
	Vertices[8] = BoxVerts[5];
	Vertices[9] = BoxVerts[1];
	Vertices[10] = BoxVerts[0];
	Vertices[11] = BoxVerts[4];
	Triangles.Add(8);
	Triangles.Add(9);
	Triangles.Add(11);
	Triangles.Add(9);
	Triangles.Add(10);
	Triangles.Add(11);
	Normals[8] = Normals[9] = Normals[10] = Normals[11] = FVector(0, 1, 0);
	Tangents[8] = Tangents[9] = Tangents[10] = Tangents[11] = FProcMeshTangent(-1.f, 0.f, 0.f);

	//Generates the verticies, triangles, normals, and tangents for the fourth face of the cube
	Vertices[12] = BoxVerts[6];
	Vertices[13] = BoxVerts[2];
	Vertices[14] = BoxVerts[1];
	Vertices[15] = BoxVerts[5];
	Triangles.Add(12);
	Triangles.Add(13);
	Triangles.Add(15);
	Triangles.Add(13);
	Triangles.Add(14);
	Triangles.Add(15);
	Normals[12] = Normals[13] = Normals[14] = Normals[15] = FVector(1, 0, 0);
	Tangents[12] = Tangents[13] = Tangents[14] = Tangents[15] = FProcMeshTangent(0.f, 1.f, 0.f);

	//Generates the verticies, triangles, normals, and tangents for the fifth face of the cube
	Vertices[16] = BoxVerts[7];
	Vertices[17] = BoxVerts[3];
	Vertices[18] = BoxVerts[2];
	Vertices[19] = BoxVerts[6];
	Triangles.Add(16);
	Triangles.Add(17);
	Triangles.Add(19);
	Triangles.Add(17);
	Triangles.Add(18);
	Triangles.Add(19);
	Normals[16] = Normals[17] = Normals[18] = Normals[19] = FVector(0, -1, 0);
	Tangents[16] = Tangents[17] = Tangents[18] = Tangents[19] = FProcMeshTangent(1.f, 0.f, 0.f);

	//Generates the verticies, triangles, normals, and tangents for the sixth face of the cube
	Vertices[20] = BoxVerts[7];
	Vertices[21] = BoxVerts[6];
	Vertices[22] = BoxVerts[5];
	Vertices[23] = BoxVerts[4];
	Triangles.Add(20);
	Triangles.Add(21);
	Triangles.Add(23);
	Triangles.Add(21);
	Triangles.Add(22);
	Triangles.Add(23);
	Normals[20] = Normals[21] = Normals[22] = Normals[23] = FVector(0, 0, -1);
	Tangents[20] = Tangents[21] = Tangents[22] = Tangents[23] = FProcMeshTangent(0.f, 1.f, 0.f);

	//Generates UVs
	UVs.Reset();
	UVs.AddUninitialized(NumVerts);
	UVs[0] = UVs[4] = UVs[8] = UVs[12] = UVs[16] = UVs[20] = FVector2D(0.f, 0.f);
	UVs[1] = UVs[5] = UVs[9] = UVs[13] = UVs[17] = UVs[21] = FVector2D(0.f, 1.f);
	UVs[2] = UVs[6] = UVs[10] = UVs[14] = UVs[18] = UVs[22] = FVector2D(1.f, 1.f);
	UVs[3] = UVs[7] = UVs[11] = UVs[15] = UVs[19] = UVs[23] = FVector2D(1.f, 0.f);
}
