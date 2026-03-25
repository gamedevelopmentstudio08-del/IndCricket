// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "CricketPlayerState.generated.h"

/**
 * CricketPlayerState — Per-player batting/bowling stats.
 */
UCLASS()
class INDCRICKET_API ACricketPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	ACricketPlayerState();

	// ── Batting Stats ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	int32 RunsScored = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	int32 BallsFaced = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	int32 Fours = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	int32 Sixes = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	bool bIsOut = false;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddRuns(int32 Runs);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void IncrementBallsFaced();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetOut();

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetStrikeRate() const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ResetStats();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
