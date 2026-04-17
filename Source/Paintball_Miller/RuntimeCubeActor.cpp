// Fill out your copyright notice in the Description page of Project Settings.

#include "RuntimeCubeActor.h"


// Sets default values
ARuntimeCubeActor::ARuntimeCubeActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	mesh = CreateDefaultSubobject < URuntimeMeshComponent >(TEXT("GeneratedMesh"));
	RootComponent = mesh;

}

// Called when the game starts or when spawned
void ARuntimeCubeActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARuntimeCubeActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARuntimeCubeActor::PostActorCreated() {
	Super::PostActorCreated();
	GenerateBoxMesh();
}
// This is called when actor is already in level and map is opened. 
void ARuntimeCubeActor::PostLoad() {
	Super::PostLoad();
	GenerateBoxMesh();
}

void ARuntimeCubeActor::GenerateBoxMesh() {
	TArray < FVector > Vertices;
	TArray < FVector > Normals;
	TArray < FRuntimeMeshTangent > Tangents;
	TArray < FVector2D > TextureCoordinates;
	TArray < int32 > Triangles;
	TArray < FColor > Colors;
	CreateBoxMesh(Vertices, Triangles, Normals, TextureCoordinates, Tangents, Colors); // Create the mesh section, specifying collision.  
	mesh->CreateMeshSection(0, Vertices, Triangles, Normals, TextureCoordinates, Colors, Tangents, true);
}
void ARuntimeCubeActor::CreateBoxMesh(TArray < FVector > & Vertices, TArray < int32 > & Triangles, TArray < FVector > & Normals, TArray < FVector2D > & UVs, TArray < FRuntimeMeshTangent > & Tangents, TArray < FColor > & Colors) {
	//resets all relevant variables and arrays
	Triangles.Reset();
	Colors.Reset();
	Vertices.Reset();
	UVs.Reset();
	Normals.Reset();
	Tangents.Reset();
	n = 0;
	x = 0;
	y = 0;

	while (y <= yMax) {//each itteration of this loop creates a new row
		while (x <= xMax) {//each itteration of this loop creates a new square in the current row

			//uses modular arithmatic to determine which corner should be raised to create a 'forrest of cones' effect
			//to make a flat plane, first comment out this if, else if statement
			if (((x % 2 != 0) && (y % 2 != 0)) && ((x % 4 != 0) && (x % 4 != 1) && (y % 4 != 0) && (y % 4 != 1)))
			{
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, -250.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, 0.f));
			}
			else if ((x % 2 == 0) && (y % 2 != 0) && ((x % 4 != 0) && (x % 4 != 1) && (y % 4 != 0) && (y % 4 != 1)))
			{
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, -250.f));
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, 0.f));
			}
			else if ((x % 2 != 0) && (y % 2 == 0) && ((x % 4 != 0) && (x % 4 != 1) && (y % 4 != 0) && (y % 4 != 1)))
			{
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, -250.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, 0.f));
			}
			else if ((x % 2 == 0) && (y % 2 == 0) && ((x % 4 != 0) && (x % 4 != 1) && (y % 4 != 0) && (y % 4 != 1)))
			{
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, -250.f));
			}
			else 
			{
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, 0.f));
				Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, 0.f));
				Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, 0.f));
			}
			//To make a flat plane, remove the comments around this snippet
			/*
			Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, 0.f));
			Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, 0.f));
			Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, 0.f));
			Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, 0.f));
			*/

			Triangles.Add(Vertices.Num() + 0);
			Triangles.Add(Vertices.Num() + 1);
			Triangles.Add(Vertices.Num() + 2);
			Triangles.Add(Vertices.Num() + 3);
			Triangles.Add(Vertices.Num() + 2);
			Triangles.Add(Vertices.Num() + 1);
			x++;
		}
		x = 0;
		y++;
	}

	UVs.AddUninitialized(Vertices.Num());
	Normals.AddUninitialized(Vertices.Num());
	Tangents.AddUninitialized(Vertices.Num());
	Colors.AddUninitialized(Vertices.Num());

	for (int i = 0; i < Vertices.Num() / 3; i++) {
		Colors[i * 3] = FColor(255, 0, 0);
		Colors[i * 3 + 1] = FColor(0, 255, 0);
		Colors[i * 3 + 2] = FColor(0, 0, 255);
	}

	//uses modular arithmatic to assign UVs, normals, and tangents
	//(might need editing because not all verticies lie in a flat plane and therefore would have different normals and tangents)
	//(but the code works for now)
	for (int i = 0; i < Vertices.Num(); i++);
	{
		switch (n % 4)
		{
		case 0:
			UVs[n] = FVector2D(0.f, 0.f);
			break;
		case 1:
			UVs[n] = FVector2D(0.f, 1.f);
			break;
		case 2:
			UVs[n] = FVector2D(1.f, 1.f);
			break;
		case 3:
			UVs[n] = FVector2D(1.f, 0.f);
			break;
		}
		Normals[n] = FVector(0, 0, -1);
		Tangents[n] = FRuntimeMeshTangent(0.f, -1.f, 0.f);
		n++;
	}
}
