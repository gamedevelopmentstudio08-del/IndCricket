// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CricketPitch.generated.h"

class UStaticMeshComponent;
class UCylinderComponent;

/**
 * CricketPitch — The ground, pitch surface, and boundary wall/trigger.
 */
UCLASS()
class INDCRICKET_API ACricketPitch : public AActor
{
	GENERATED_BODY()

public:
	ACricketPitch();

	virtual void BeginPlay() override;

	// ── Components ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> GroundMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> PitchMesh;

	// Wait, Unreal doesn't have UCylinderComponent natively, we'll use a Box or Sphere for boundary
	// or just calculate distance from center in ScoreManager.
	// We'll use a large BoxComponent as a simple trigger in 4 directions, or just calculate radial distance.

	// ── Properties ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Field")
	float BoundaryRadius = 7000.f; // 70 meters

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Field")
	float InnerCircleRadius = 3000.f; // 30 meters

	// ── Functions ──
	UFUNCTION(BlueprintPure, Category = "Field")
	bool IsBallOutOfBounds(FVector BallLocation) const;

	UFUNCTION(BlueprintPure, Category = "Field")
	bool IsSix(FVector BallLocation, float BallHeight) const;
};
