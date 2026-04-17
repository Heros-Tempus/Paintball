// Fill out your copyright notice in the Description page of Project Settings.
//GAM-415 Timothy Miller: Dynamic Mesh Component (Terrain)

//I adapted this code from the RuntimeCube actor from the tutorial
//I changed the code in the CreateBoxMesh to create a plane instead
//I renamed CreateBoxMesh to CreateTerrainMesh

//The dimensions of the terrain mesh is determined by the values of xMax and yMax
//The values of xMax and yMax are UPROPERTIES set to EditAnywhere
//So that the size of the plane can be changed in the unreal editor

//The shape of the plane is determined by the value in choice
//which is also editable in the editor


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RuntimeMeshComponent.h"  
#include "TerrainActor.generated.h"

UCLASS()
class PAINTBALL_MILLER_API ATerrainActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATerrainActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere)
		int xMax = 100;//determines maximum squares to generate in each row
	UPROPERTY(EditAnywhere)
		int yMax = 100;//determines maximum rows to generate

	virtual void PostActorCreated() override;
	virtual void PostLoad() override;
	virtual void GenerateTerrainMesh();
	virtual void CreateTerrainMesh(TArray < FVector > & Vertices, TArray < int32 > & Triangles, TArray < FVector > & Normals, TArray < FVector2D > & UVs, TArray < FRuntimeMeshTangent > & Tangents, TArray < FColor > & Colors);

private:
	UPROPERTY(VisibleAnywhere)
		URuntimeMeshComponent * mesh;

	UPROPERTY(EditAnywhere, meta=(ToolTip = "Chooses which variety of terrain to make, valid values are 1, 2, or 3"))
	int choice = 1;

	int n;//counts total number of verticies generated (used in an algorithm to assign UVs)
	int x;//counts the number of squares drawn in each row
	int y;//counts the number of rows to draw
};
