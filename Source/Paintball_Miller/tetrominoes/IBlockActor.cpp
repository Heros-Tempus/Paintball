// Fill out your copyright notice in the Description page of Project Settings.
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
#include "IBlockActor.h"
#include "Engine.h"


// Sets default values
AIBlockActor::AIBlockActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Create four procedural mesh components to build the tetronimoe (only attatches the mesh component to the actor, does not generate the mesh)
	mesh1 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh1"));
	mesh2 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh2"));
	mesh3 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh3"));
	mesh4 = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh4"));

	//Creates four box components to encase the procedural meshes and detect hit events
	boxComp1 = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp1"));
	boxComp1->BodyInstance.SetCollisionProfileName("BlockAllDynamic");
	boxComp1->SetNotifyRigidBodyCollision(true);
	boxComp1->OnComponentHit.AddDynamic(this, &AIBlockActor::OnBlockHit);

	boxComp2 = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp2"));
	boxComp2->BodyInstance.SetCollisionProfileName("BlockAllDynamic");
	boxComp2->SetNotifyRigidBodyCollision(true);
	boxComp2->OnComponentHit.AddDynamic(this, &AIBlockActor::OnBlockHit);

	boxComp3 = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp3"));
	boxComp3->BodyInstance.SetCollisionProfileName("BlockAllDynamic");
	boxComp3->SetNotifyRigidBodyCollision(true);
	boxComp3->OnComponentHit.AddDynamic(this, &AIBlockActor::OnBlockHit);

	boxComp4 = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp4"));
	boxComp4->BodyInstance.SetCollisionProfileName("BlockAllDynamic");
	boxComp4->SetNotifyRigidBodyCollision(true);
	boxComp4->OnComponentHit.AddDynamic(this, &AIBlockActor::OnBlockHit);
}


// Called when the game starts or when spawned
void AIBlockActor::BeginPlay()
{
	Super::BeginPlay();

	//creates a dynamic instance of the material assigned to this actor and assigns the dynamic material instance to all of the meshes
	m_dynamicMaterialInstance = UMaterialInstanceDynamic::Create(m_dynamicMaterial, this);
	mesh1->SetMaterial(0, m_dynamicMaterialInstance);
	mesh2->SetMaterial(0, m_dynamicMaterialInstance);
	mesh3->SetMaterial(0, m_dynamicMaterialInstance);
	mesh4->SetMaterial(0, m_dynamicMaterialInstance);
}

// Called every frame
void AIBlockActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AIBlockActor::OnBlockHit(UPrimitiveComponent * HitComp, AActor * OtherActor, UPrimitiveComponent * OtherComp, FVector NormalImpulse, const FHitResult & Hit)
{
	APaintball_MillerProjectile * projectile = Cast<APaintball_MillerProjectile>(OtherActor);
	if ((OtherActor != NULL) && (OtherActor != this) && (OtherComp != NULL) && (projectile != nullptr))
	{//checks if the hit is a valid hit from another actor, and if that other actor is a projectile

		//change the color parameter of the dynamic material to red (probably should change this in the future to shift through a range of colors to reflect the diminishing returns of ValToAddToK)
		m_dynamicMaterialInstance->SetVectorParameterValue("Color", FLinearColor(1, 0, 0));
		
		APaintball_MillerCharacter * character = Cast<APaintball_MillerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
		if (character != nullptr)
		{//cast to the player character to modify the value of k used by the global shader
			character->AddToK(ValToAddToK);
			ValToAddToK = FMath::Clamp((ValToAddToK/2), 0.01f, 10.0f);
		}
	}
}

void AIBlockActor::PostActorCreated() {
	Super::PostActorCreated();
	GenerateBoxMesh();

	//Positions the four meshes
	mesh1->SetRelativeLocation(FVector(0, 0, 0));
	mesh2->SetRelativeLocation(FVector(100, 0, 0));
	mesh3->SetRelativeLocation(FVector(200, 0, 0));
	mesh4->SetRelativeLocation(FVector(300, 0, 0));

	//Positions and scales the four box components
	boxComp1->SetRelativeLocation(FVector(0, 0, 0));
	boxComp1->SetRelativeScale3D(FVector(1.75, 1.75, 1.75));

	boxComp2->SetRelativeLocation(FVector(100, 0, 0));
	boxComp2->SetRelativeScale3D(FVector(1.75, 1.75, 1.75));

	boxComp3->SetRelativeLocation(FVector(200, 0, 0));
	boxComp3->SetRelativeScale3D(FVector(1.75, 1.75, 1.75));

	boxComp4->SetRelativeLocation(FVector(300, 0, 0));
	boxComp4->SetRelativeScale3D(FVector(1.75, 1.75, 1.75));

}
// This is called when actor is already in level and map is opened. 
void AIBlockActor::PostLoad() {
	Super::PostLoad();
	GenerateBoxMesh();
}

void AIBlockActor::GenerateBoxMesh() {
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
void AIBlockActor::CreateBoxMesh(FVector BoxRadius, TArray < FVector > & Vertices, TArray < int32 > & Triangles, TArray < FVector > & Normals, TArray < FVector2D > & UVs, TArray < FProcMeshTangent > & Tangents, TArray < FColor > & Colors) {
	FVector BoxVerts[8];
	BoxVerts[0] = FVector(-BoxRadius.X, BoxRadius.Y, BoxRadius.Z);
	BoxVerts[1] = FVector(BoxRadius.X, BoxRadius.Y, BoxRadius.Z);
	BoxVerts[2] = FVector(BoxRadius.X, -BoxRadius.Y, BoxRadius.Z);
	BoxVerts[3] = FVector(-BoxRadius.X, -BoxRadius.Y, BoxRadius.Z);
	BoxVerts[4] = FVector(-BoxRadius.X, BoxRadius.Y, -BoxRadius.Z);
	BoxVerts[5] = FVector(BoxRadius.X, BoxRadius.Y, -BoxRadius.Z);
	BoxVerts[6] = FVector(BoxRadius.X, -BoxRadius.Y, -BoxRadius.Z);
	BoxVerts[7] = FVector(-BoxRadius.X, -BoxRadius.Y, -BoxRadius.Z); // Generate triangles (from quads). 
	Triangles.Reset();
	const int32 NumVerts = 24; // 6 faces x 4 verts per face 
	Colors.Reset();
	Colors.AddUninitialized(NumVerts);
	for (int i = 0; i < NumVerts / 3; i++) {
		Colors[i * 3] = FColor(255, 0, 0);
		Colors[i * 3 + 1] = FColor(0, 255, 0);
		Colors[i * 3 + 2] = FColor(0, 0, 255);
	}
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

	//Generates the verticies, triangles, normals, and tangents for the third face of the cube
	Normals[4] = Normals[5] = Normals[6] = Normals[7] = FVector(-1, 0, 0);
	Tangents[4] = Tangents[5] = Tangents[6] = Tangents[7] = FProcMeshTangent(0.f, -1.f, 0.f);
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
