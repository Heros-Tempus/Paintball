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
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Paintball_MillerProjectile.h"
#include "Paintball_MillerCharacter.h"
#include "Components/BoxComponent.h"
#include "ProceduralMeshComponent.h"
#include "IBlockActor.generated.h"

UCLASS()
class PAINTBALL_MILLER_API AIBlockActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AIBlockActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostActorCreated() override;
	virtual void PostLoad() override;
	virtual void GenerateBoxMesh();
	virtual void CreateBoxMesh(FVector BoxRadius, TArray <FVector> & Vertices, TArray <int32> & Triangles, TArray <FVector> & Normals, TArray <FVector2D> & UVs, TArray <FProcMeshTangent> & Tangents, TArray <FColor> & Colors);
	float ValToAddToK = 5.0;

private:
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh1;
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh2;
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh3;
	UPROPERTY(VisibleAnywhere)
		UProceduralMeshComponent * mesh4;

	UPROPERTY(VisibleAnywhere)
		class UBoxComponent* boxComp1;
	UPROPERTY(VisibleAnywhere)
		class UBoxComponent* boxComp2;
	UPROPERTY(VisibleAnywhere)
		class UBoxComponent* boxComp3;
	UPROPERTY(VisibleAnywhere)
		class UBoxComponent* boxComp4;


	UPROPERTY(EditAnywhere) 
		UMaterialInterface * m_dynamicMaterial;
	UPROPERTY() 
		UMaterialInstanceDynamic * m_dynamicMaterialInstance;

	UFUNCTION()
		void OnBlockHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
