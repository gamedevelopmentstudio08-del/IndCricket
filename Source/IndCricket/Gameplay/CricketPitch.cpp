// Copyright IndCricket. All Rights Reserved.

#include "CricketPitch.h"
#include "Components/StaticMeshComponent.h"

ACricketPitch::ACricketPitch()
{
	PrimaryActorTick.bCanEverTick = false;

	GroundMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GroundMesh"));
	RootComponent = GroundMesh;

	PitchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PitchMesh"));
	PitchMesh->SetupAttachment(RootComponent);
	PitchMesh->SetRelativeLocation(FVector(0.f, 0.f, 1.f)); // Slightly above ground
}

void ACricketPitch::BeginPlay()
{
	Super::BeginPlay();
}

bool ACricketPitch::IsBallOutOfBounds(FVector BallLocation) const
{
	// Distance from center of pitch
	FVector Center2D = GetActorLocation();
	Center2D.Z = 0.f;

	FVector Ball2D = BallLocation;
	Ball2D.Z = 0.f;

	float Dist = FVector::Distance(Center2D, Ball2D);
	return Dist >= BoundaryRadius;
}

bool ACricketPitch::IsSix(FVector BallLocation, float BallHeight) const
{
	// If ball crosses boundary in the air (height > small threshold)
	return IsBallOutOfBounds(BallLocation) && BallHeight > 50.f;
}
