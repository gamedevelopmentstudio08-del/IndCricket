// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WicketActor.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWicketBroken);

/**
 * WicketActor — 3 Stumps and 2 Bails. Detects ball hits and triggers physics.
 */
UCLASS()
class INDCRICKET_API AWicketActor : public AActor
{
	GENERATED_BODY()

public:
	AWicketActor();

	virtual void BeginPlay() override;

	// ── Components ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> HitBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> OffStump;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MiddleStump;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> LegStump;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> LeftBail;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> RightBail;

	// ── Event ──
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnWicketBroken OnWicketBroken;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Wickets")
	void BreakWicket(FVector HitVelocity);

	UFUNCTION(BlueprintCallable, Category = "Wickets")
	void ResetWicket();

protected:
	UFUNCTION()
	void OnHitBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	UPROPERTY(ReplicatedUsing = OnRep_bIsBroken)
	bool bIsBroken = false;

	UFUNCTION()
	void OnRep_bIsBroken();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
