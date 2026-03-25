// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "../Player/BatsmanPawn.h"
#include "../AI/BowlerPawn.h"
#include "CricketAnimInstance.generated.h"

/**
 * CricketAnimInstance — Handles blending, montages, and notifies for shots & bowls.
 */
UCLASS()
class INDCRICKET_API UCricketAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	// ── References ──
	UPROPERTY(BlueprintReadOnly, Category = "References")
	ABatsmanPawn* BatsmanPawn;

	UPROPERTY(BlueprintReadOnly, Category = "References")
	ABowlerPawn* BowlerPawn;

	// ── State ──
	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsBatsman = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsBowler = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsPlayingShot = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsBowling = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	float MoveSpeed = 0.f; // For bowler run-up
};
