// Copyright 1998-2017 Epic Games, Inc. All Rights Reserved.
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

//GAM-415 Timothy Miller <Mod 3>: Dynamic Material (Fog of War)
//I made use of the setPannerSpeed() function I made in the fog code
//I put it into the functions for turning the character
//So that the fog would react to the player turning
//I had to create new definitions for the axis bindings Turn and LookUp
//because they were calling the AddControllerInput functions directly
//Now, the new function definitions call the AddControllerInput and call setPannerSpeed()
//Additionally, I added code to the end of the BeginPlay() function
//The code spawns a Fog actor
//Positions the Fog actor relative to the player character
//Rotates the Fog actor to face the character
//then attaches the Fog actor to character's camera so that it will move with the player

#include "Paintball_MillerCharacter.h"
#include "Paintball_MillerProjectile.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/InputSettings.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "MotionControllerComponent.h"
#include "ProceduralMeshComponent.h"
#include "TetrominoeActor.h"
#include "BonusCube.h"


DEFINE_LOG_CATEGORY_STATIC(LogFPChar, Warning, All);

//////////////////////////////////////////////////////////////////////////
// APaintball_MillerCharacter


GameState APaintball_MillerCharacter::GetGameState()
{
	return enumGameState;
}

APaintball_MillerCharacter::APaintball_MillerCharacter()
{
	EndColorBuildup = 0;
	EndColorBuildupDirection = 1;
	PixelShaderTopLeftColor = FColor::Green;
	ComputeShaderSimulationSpeed = 1.0;
	ComputeShaderBlend = 0.5f;
	ComputeShaderBlendScalar = 0;
	TotalElapsedTime = 0;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

	// set our turn rates for input
	BaseTurnRate = 45.f;
	BaseLookUpRate = 45.f;

	// Create a CameraComponent	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->RelativeLocation = FVector(-39.56f, 1.75f, 64.f); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create a mesh component that will be used when being viewed from a '1st person' view (when controlling this pawn)
	Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
	Mesh1P->SetOnlyOwnerSee(true);
	Mesh1P->SetupAttachment(FirstPersonCameraComponent);
	Mesh1P->bCastDynamicShadow = false;
	Mesh1P->CastShadow = false;
	Mesh1P->RelativeRotation = FRotator(1.9f, -19.19f, 5.2f);
	Mesh1P->RelativeLocation = FVector(-0.5f, -4.4f, -155.7f);

	// Create a gun mesh component
	FP_Gun = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FP_Gun"));
	FP_Gun->SetOnlyOwnerSee(true);			// only the owning player will see this mesh
	FP_Gun->bCastDynamicShadow = false;
	FP_Gun->CastShadow = false;
	// FP_Gun->SetupAttachment(Mesh1P, TEXT("GripPoint"));
	//FP_Gun->SetupAttachment(RootComponent);

	FP_MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
	FP_MuzzleLocation->SetupAttachment(FP_Gun);
	FP_MuzzleLocation->SetRelativeLocation(FVector(0.2f, 48.4f, -10.6f));

	// Default offset from the character location for projectiles to spawn
	GunOffset = FVector(100.0f, 0.0f, 10.0f);

	// Note: The ProjectileClass and the skeletal mesh/anim blueprints for Mesh1P, FP_Gun, and VR_Gun 
	// are set in the derived blueprint asset named MyCharacter to avoid direct content references in C++.

	// Create VR Controllers.
	R_MotionController = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("R_MotionController"));
	R_MotionController->Hand = EControllerHand::Right;
	R_MotionController->SetupAttachment(RootComponent);
	L_MotionController = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("L_MotionController"));
	L_MotionController->SetupAttachment(RootComponent);

	// Create a gun and attach it to the right-hand VR controller.
	// Create a gun mesh component
	VR_Gun = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VR_Gun"));
	VR_Gun->SetOnlyOwnerSee(true);			// only the owning player will see this mesh
	VR_Gun->bCastDynamicShadow = false;
	VR_Gun->CastShadow = false;
	VR_Gun->SetupAttachment(R_MotionController);
	VR_Gun->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

	VR_MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("VR_MuzzleLocation"));
	VR_MuzzleLocation->SetupAttachment(VR_Gun);
	VR_MuzzleLocation->SetRelativeLocation(FVector(0.000004, 53.999992, 10.000000));
	VR_MuzzleLocation->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));		// Counteract the rotation of the VR gun model.

	// Uncomment the following line to turn motion controllers on by default:
	//bUsingMotionControllers = true;
}

void APaintball_MillerCharacter::BeginPlay()
{
	PixelShading = new FPixelShaderUsageExample(PixelShaderTopLeftColor, GetWorld()->Scene->GetFeatureLevel());
	ComputeShading = new FComputeShaderUsageExample(ComputeShaderSimulationSpeed, 1024, 1024, GetWorld()->Scene->GetFeatureLevel());

	// Call the base class  
	Super::BeginPlay();

	//Attach gun mesh component to Skeleton, doing it here because the skeleton is not yet created in the constructor
	FP_Gun->AttachToComponent(Mesh1P, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("GripPoint"));

	// Show or hide the two versions of the gun based on whether or not we're using motion controllers.
	if (bUsingMotionControllers)
	{
		VR_Gun->SetHiddenInGame(false, true);
		Mesh1P->SetHiddenInGame(true, true);
	}
	else
	{
		VR_Gun->SetHiddenInGame(true, true);
		Mesh1P->SetHiddenInGame(false, true);
	}
	
	//spawn the fog actor
	m_fog = GetWorld()->SpawnActor<AFog>(AFog::StaticClass());

	//position the fog actor to fill the player's field of view
	m_fog->AddActorLocalOffset(FVector(100, 0, 0));
	m_fog->AddActorLocalRotation(FQuat(FVector(0, 1, 0), -PI / 2));
	m_fog->AddActorLocalRotation(FQuat(FVector(0, 0, 1), PI / 2));

	//attach the fog actor to the player
	m_fog->AttachToActor(this, FAttachmentTransformRules::KeepRelativeTransform);
	m_fog->AttachToComponent(FirstPersonCameraComponent, FAttachmentTransformRules::KeepRelativeTransform);

	m_fog->SetOwner(this);//sets player character as owner
	m_fog->bOnlyRelevantToOwner = true;//only replicates for owner (should keep other players from seeing the fog if multiplayer is added)
	
}

void APaintball_MillerCharacter::BeginDestroy() {
	//clean up PixelShading and ComputeShading
	Super::BeginDestroy();
	if (PixelShading) {
		delete PixelShading;
	}
	if (ComputeShading) {
		delete ComputeShading;
	}
}

void APaintball_MillerCharacter::SavePixelShaderOutput() {
	PixelShading->Save();
}
void APaintball_MillerCharacter::SaveComputeShaderOutput() {
	ComputeShading->Save();
}
void APaintball_MillerCharacter::ModifyComputeShaderBlend(float NewScalar) {
	ComputeShaderBlendScalar = NewScalar;
}
void APaintball_MillerCharacter::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);
	TotalElapsedTime += DeltaSeconds;
	if (PixelShading) {
		EndColorBuildup = FMath::Clamp(EndColorBuildup + DeltaSeconds * EndColorBuildupDirection, 0.0f, 1.0f);
		if (EndColorBuildup >= 1.0 || EndColorBuildup <= 0) {
			EndColorBuildupDirection *= -1;
		}
		FTexture2DRHIRef InputTexture = NULL;
		if (ComputeShading) {
			ComputeShading->ExecuteComputeShader(TotalElapsedTime);
			InputTexture = ComputeShading->GetTexture(); //This is the output texture from the compute shader that gets passed to the pixel shader. 
		}
		ComputeShaderBlend = FMath::Clamp(ComputeShaderBlend + ComputeShaderBlendScalar * DeltaSeconds, 0.0f, 1.0f);
		PixelShading->ExecutePixelShader(RenderTarget, InputTexture, FColor(EndColorBuildup * 255, 0, 0, 255), ComputeShaderBlend);//apply output of PixelShader to RenderTarget, which is used as a texture in MAT_RT01
	}

	if (k == -9.0f)
	{
		enumGameState = GameState::Ended;

		APlayerController* PC = Cast<APlayerController>(GetController());

		if (PC)
		{
			FInputModeGameAndUI Mode;
			Mode.SetLockMouseToViewport(true);
			Mode.SetHideCursorDuringCapture(false);
			PC->SetInputMode(Mode);
			PC->bShowMouseCursor = true;
			PC->bEnableClickEvents = true;
			PC->bEnableMouseOverEvents = true;
		}
	}

	if (bonusTime > 0)
	{//if the bonus is active, then recude the bonus time remaining
		bonusTime = bonusTime - DeltaSeconds;
	}
	else
	{//if bonus has fallen below 0, then set it to 0
		bonusTime = 0;
	}
}

//////////////////////////////////////////////////////////////////////////
// Input

void APaintball_MillerCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// set up gameplay key bindings
	check(PlayerInputComponent);

	// Bind jump events
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

	// Bind fire event
	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &APaintball_MillerCharacter::OnFire);

	// Enable touchscreen input
	EnableTouchscreenMovement(PlayerInputComponent);

	PlayerInputComponent->BindAction("ResetVR", IE_Pressed, this, &APaintball_MillerCharacter::OnResetVR);

	// Bind movement events
	PlayerInputComponent->BindAxis("MoveForward", this, &APaintball_MillerCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &APaintball_MillerCharacter::MoveRight);

	// We have 2 versions of the rotation bindings to handle different kinds of devices differently
	// "turn" handles devices that provide an absolute delta, such as a mouse.
	// "turnrate" is for devices that we choose to treat as a rate of change, such as an analog joystick
	PlayerInputComponent->BindAxis("Turn", this, &APaintball_MillerCharacter::Turn);
	PlayerInputComponent->BindAxis("TurnRate", this, &APaintball_MillerCharacter::TurnAtRate);
	PlayerInputComponent->BindAxis("LookUp", this, &APaintball_MillerCharacter::LookUp);
	PlayerInputComponent->BindAxis("LookUpRate", this, &APaintball_MillerCharacter::LookUpAtRate);

	PlayerInputComponent->BindAction("SavePixelShaderOutput", IE_Pressed, this, &APaintball_MillerCharacter::SavePixelShaderOutput);
	PlayerInputComponent->BindAction("SaveComputeShaderOutput", IE_Pressed, this, &APaintball_MillerCharacter::SaveComputeShaderOutput);
	PlayerInputComponent->BindAxis("ComputeShaderBlend", this, &APaintball_MillerCharacter::ModifyComputeShaderBlend);
}

void APaintball_MillerCharacter::AddToK(float val)
{//adds some value to k, k is clamped between 11 and -9 because k is used to create effects with the Foo global shader (taken from the tutorial) and values beyond this range create odd effects
	k = FMath::Clamp((k + val), -9.0f, 11.0f);
}

float APaintball_MillerCharacter::GetK()
{//returns the value of k
	return k;
}

void APaintball_MillerCharacter::AddToScore(float val)
{// Adds the passed float to the score, also adds a bonus derived from the value in BonusTime

	Score = Score + val + (bonusTime * 100);
}

float APaintball_MillerCharacter::GetScore()
{
	return Score;
}

void APaintball_MillerCharacter::AddToBonusTime(float val)
{
	bonusTime = bonusTime + val;
}

float APaintball_MillerCharacter::returnBonusTime()
{
	return bonusTime;
}

UMaterialInterface * APaintball_MillerCharacter::ReturnBonusMAT()
{
	return MaterialToApplyToBonusCube;
}

void APaintball_MillerCharacter::Turn(float Value)
{
	m_fog->setPannerSpeed((Value / 100), 0);//change the lateral movement of the fog in response to the player turning
	AddControllerYawInput(Value);
}
void APaintball_MillerCharacter::LookUp(float Value)
{
	m_fog->setPannerSpeed(0, (Value / 100));//change the vertical movement of the fog in response to the player looking up/down
	AddControllerPitchInput(Value);
}

void APaintball_MillerCharacter::OnFire()
{
	if (enumGameState == GameState::Playing)//if the game is active then allow the fire to happen
	{
		// try and fire a projectile
		if (ProjectileClass != NULL)
		{
			UWorld* const World = GetWorld();
			if (World != NULL)
			{
				if (bUsingMotionControllers)
				{
					const FRotator SpawnRotation = VR_MuzzleLocation->GetComponentRotation();
					const FVector SpawnLocation = VR_MuzzleLocation->GetComponentLocation();
					World->SpawnActor<APaintball_MillerProjectile>(ProjectileClass, SpawnLocation, SpawnRotation);
				}
				else
				{
					const FRotator SpawnRotation = GetControlRotation();
					// MuzzleOffset is in camera space, so transform it to world space before offsetting from the character location to find the final muzzle position
					const FVector SpawnLocation = ((FP_MuzzleLocation != nullptr) ? FP_MuzzleLocation->GetComponentLocation() : GetActorLocation()) + SpawnRotation.RotateVector(GunOffset);

					//Set Spawn Collision Handling Override
					FActorSpawnParameters ActorSpawnParams;
					ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

					// spawn the projectile at the muzzle
					World->SpawnActor<APaintball_MillerProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, ActorSpawnParams);
				}
			}
		}

		// try and play the sound if specified
		if (FireSound != NULL)
		{
			UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
		}

		// try and play a firing animation if specified
		if (FireAnimation != NULL)
		{
			// Get the animation object for the arms mesh
			UAnimInstance* AnimInstance = Mesh1P->GetAnimInstance();
			if (AnimInstance != NULL)
			{
				AnimInstance->Montage_Play(FireAnimation, 1.f);
			}
		}
	}
}

void APaintball_MillerCharacter::OnResetVR()
{
	UHeadMountedDisplayFunctionLibrary::ResetOrientationAndPosition();
}

void APaintball_MillerCharacter::BeginTouch(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	if (TouchItem.bIsPressed == true)
	{
		return;
	}
	TouchItem.bIsPressed = true;
	TouchItem.FingerIndex = FingerIndex;
	TouchItem.Location = Location;
	TouchItem.bMoved = false;
}

void APaintball_MillerCharacter::EndTouch(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	if (TouchItem.bIsPressed == false)
	{
		return;
	}
	if ((FingerIndex == TouchItem.FingerIndex) && (TouchItem.bMoved == false))
	{
		OnFire();
	}
	TouchItem.bIsPressed = false;
}

//Commenting this section out to be consistent with FPS BP template.
//This allows the user to turn without using the right virtual joystick

//void APaintball_MillerCharacter::TouchUpdate(const ETouchIndex::Type FingerIndex, const FVector Location)
//{
//	if ((TouchItem.bIsPressed == true) && (TouchItem.FingerIndex == FingerIndex))
//	{
//		if (TouchItem.bIsPressed)
//		{
//			if (GetWorld() != nullptr)
//			{
//				UGameViewportClient* ViewportClient = GetWorld()->GetGameViewport();
//				if (ViewportClient != nullptr)
//				{
//					FVector MoveDelta = Location - TouchItem.Location;
//					FVector2D ScreenSize;
//					ViewportClient->GetViewportSize(ScreenSize);
//					FVector2D ScaledDelta = FVector2D(MoveDelta.X, MoveDelta.Y) / ScreenSize;
//					if (FMath::Abs(ScaledDelta.X) >= 4.0 / ScreenSize.X)
//					{
//						TouchItem.bMoved = true;
//						float Value = ScaledDelta.X * BaseTurnRate;
//						AddControllerYawInput(Value);
//					}
//					if (FMath::Abs(ScaledDelta.Y) >= 4.0 / ScreenSize.Y)
//					{
//						TouchItem.bMoved = true;
//						float Value = ScaledDelta.Y * BaseTurnRate;
//						AddControllerPitchInput(Value);
//					}
//					TouchItem.Location = Location;
//				}
//				TouchItem.Location = Location;
//			}
//		}
//	}
//}

void APaintball_MillerCharacter::MoveForward(float Value)
{
	if (Value != 0.0f)
	{
		// add movement in that direction
		AddMovementInput(GetActorForwardVector(), Value);
	}
}

void APaintball_MillerCharacter::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		// add movement in that direction
		AddMovementInput(GetActorRightVector(), Value);
	}
}

void APaintball_MillerCharacter::TurnAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerYawInput(Rate * BaseTurnRate * GetWorld()->GetDeltaSeconds());

	m_fog->setPannerSpeed((Rate / 100), 0);//change the lateral movement of the fog in response to the player turning
}

void APaintball_MillerCharacter::LookUpAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerPitchInput(Rate * BaseLookUpRate * GetWorld()->GetDeltaSeconds());

	m_fog->setPannerSpeed(0, (Rate/100));//change the vertical movement of the fog in response to the player looking up/down
}

bool APaintball_MillerCharacter::EnableTouchscreenMovement(class UInputComponent* PlayerInputComponent)
{
	if (FPlatformMisc::SupportsTouchInput() || GetDefault<UInputSettings>()->bUseMouseForTouch)
	{
		PlayerInputComponent->BindTouch(EInputEvent::IE_Pressed, this, &APaintball_MillerCharacter::BeginTouch);
		PlayerInputComponent->BindTouch(EInputEvent::IE_Released, this, &APaintball_MillerCharacter::EndTouch);

		//Commenting this out to be more consistent with FPS BP template.
		//PlayerInputComponent->BindTouch(EInputEvent::IE_Repeat, this, &APaintball_MillerCharacter::TouchUpdate);
		return true;
	}
	
	return false;
}
