// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RuntimeMeshComponent.h"  
#include "RuntimeCubeActor.generated.h"

UCLASS()
class PAINTBALL_MILLER_API ARuntimeCubeActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARuntimeCubeActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere)
	int xMax = 100;//determines maximum squares to generate in each row
	UPROPERTY(EditAnywhere)
	int yMax = 100;//determines maximum rows to generate

	virtual void PostActorCreated() override;
	virtual void PostLoad() override;
	virtual void GenerateBoxMesh();
	virtual void CreateBoxMesh(TArray < FVector > & Vertices, TArray < int32 > & Triangles, TArray < FVector > & Normals, TArray < FVector2D > & UVs, TArray < FRuntimeMeshTangent > & Tangents, TArray < FColor > & Colors);

private:
	UPROPERTY(VisibleAnywhere)
		URuntimeMeshComponent * mesh;
	
	int n;//counts total number of verticies generated (used in an algorithm to assign UVs)
	int x;//counts the number of squares drawn in each row
	int y;//counts the number of rows to draw
};
