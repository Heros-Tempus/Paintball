// Fill out your copyright notice in the Description page of Project Settings.

#include "MyActor.h"


// Sets default values
AMyActor::AMyActor()
{
	mesh = CreateDefaultSubobject  <UProceduralMeshComponent>(TEXT("GeneratedMesh"));
	RootComponent = mesh;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	
}
void  AMyActor::PostActorCreated() {
	Super::PostActorCreated();
	CreateSquare();
}   // This is called when actor is already in level and map is opened.  
void  AMyActor::PostLoad() {
	Super::PostLoad();
	CreateSquare();
}
void  AMyActor::CreateSquare() {
	TArray <FVector> Vertices;
	TArray <int32> Triangles;
	TArray <FVector> Normals;
	TArray < FColor > Colors;
	int x = 0;
	int y = 0;
	int z = 0;
	while (y <= 100){
		while (x <= 100) {
			Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 0.f, 0.f));
			Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 0.f, 0.f));
			Vertices.Add(FVector((x * 100) + 0.f, (y * 100) + 100.f, 0.f));
			Vertices.Add(FVector((x * 100) + 100.f, (y * 100) + 100.f, 0.f));
			Triangles.Add(z + 0);
			Triangles.Add(z + 1);
			Triangles.Add(z + 2);
			Triangles.Add(z + 3);
			Triangles.Add(z + 2);
			Triangles.Add(z + 1);
			z=z+4;
			x++;
		}
		x = 0;
		y++;
	}
	/*
	Vertices.Add(FVector(0.f, 0.f, 0.f));
	Vertices.Add(FVector(0.f, 100.f, 0.f));
	Vertices.Add(FVector(0.f, 0.f, 100.f));
	Vertices.Add(FVector(0.f, 100.f, 100.f));
	Triangles.Add(0);
	Triangles.Add(1);
	Triangles.Add(2);
	Triangles.Add(3);
	Triangles.Add(2);
	Triangles.Add(1);*/
	
	for (int32 i = 0; i < Vertices.Num(); i++) {
		Normals.Add(FVector(0.f, 0.f, 1.f));
		Colors.Add(FColor::Blue);
	} // Optional arrays.
	TArray <FVector2D> UV0;
	TArray <FProcMeshTangent> Tangents;
	mesh->CreateMeshSection(0, Vertices, Triangles, Normals, UV0, Colors, Tangents, true);
}


