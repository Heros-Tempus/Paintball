// Fill out your copyright notice in the Description page of Project Settings.
//GAM-415 Timothy Miller: Dynamic Material (Fog of War)

//Most of the code came from the tutorial
//However, I added the function setPannerSpeed(Float, Float)
//The function gets a parameterized vector from the FogMat
//Then adds the values passed to the function to the X and Y values of the vector

//The vector is used by a panner node in the FogMat
#pragma once

#include "CoreMinimal.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "GameFramework/Actor.h"
#include "Fog.generated.h"

UCLASS()
class PAINTBALL_MILLER_API AFog : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFog();
	virtual void PostInitializeComponents() override;
	// Set the fog size
	void setSize(float);
	// Reveal a portion of the fog  
	//void revealSmoothCircle(const FVector2D & pos, float radius);
	void setPannerSpeed(float x, float y);

private:
	//void UpdateTextureRegions(UTexture2D * Texture, int32 MipIndex, uint32 NumRegions, FUpdateTextureRegion2D * Regions, uint32 SrcPitch, uint32 SrcBpp, uint8 * SrcData, bool bFreeData);
	// Fog texture size  
	static const int m_textureSize = 512;
	UPROPERTY() UStaticMeshComponent * m_squarePlane;
	UPROPERTY() UTexture2D * m_dynamicTexture;
	UPROPERTY() UMaterialInterface * m_dynamicMaterial;
	UPROPERTY() UMaterialInstanceDynamic * m_dynamicMaterialInstance;
	uint8 m_pixelArray[m_textureSize * m_textureSize];
	FUpdateTextureRegion2D m_wholeTextureRegion;
	float m_coverSize;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	
};
