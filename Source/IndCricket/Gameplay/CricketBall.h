// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../AI/BowlerPawn.h"
#include "CricketBall.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

/**
 * CricketBall — Physics, trajectory, bounce, and bat/stump collisions.
 */
UCLASS()
class INDCRICKET_API ACricketBall : public AActor
{
	GENERATED_BODY()

public:
	ACricketBall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ── Components ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CollisionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BallMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	// ── State ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "State")
	bool bHasBounced = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "State")
	bool bHasBeenHit = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	EDeliveryType DeliveryType = EDeliveryType::FastStraight;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Ball")
	void InitializeDelivery(EDeliveryType Type);

	UFUNCTION(BlueprintCallable, Category = "Ball")
	void ApplyBatHit(FVector HitDirection, float Power);

protected:
	UFUNCTION()
	void OnBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity);

	// Custom trajectory before the bounce (spline or curved path logic)
	void ApplyPreBounceTrajectory(float DeltaTime);

	// Apply deviation off the pitch for spin/seam
	void ApplyPitchDeviation(const FHitResult& ImpactResult);

private:
	FVector StartLocation;
	FVector TargetPitchLocation;
	float TimeSinceLaunch = 0.f;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
