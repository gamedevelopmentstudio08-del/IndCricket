// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CricketGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnScoreUpdated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBallDelivered);

/**
 * CricketGameState — Replicated scoreboard data visible to all clients.
 */
UCLASS()
class INDCRICKET_API ACricketGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ACricketGameState();

	// ── Replicated Score Data ──
	UPROPERTY(ReplicatedUsing = OnRep_Score, BlueprintReadOnly, Category = "Score")
	int32 TotalRuns = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 TotalWickets = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 CurrentOverNumber = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 CurrentBallNumber = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 CurrentInningsNumber = 1;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 Innings1FinalScore = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 TargetScore = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	float CurrentRunRate = 0.f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	float RequiredRunRate = 0.f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 LastBallRuns = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	FString LastBallResult = TEXT("");

	// ── Events ──
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnScoreUpdated OnScoreUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBallDelivered OnBallDelivered;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Score")
	void UpdateScore(int32 Runs, int32 Wickets, int32 Over, int32 Ball, int32 Innings);

	UFUNCTION(BlueprintCallable, Category = "Score")
	void SetLastBallResult(int32 Runs, const FString& ResultText);

	UFUNCTION(BlueprintPure, Category = "Score")
	FString GetScoreString() const;

	UFUNCTION(BlueprintPure, Category = "Score")
	FString GetOversString() const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_Score();
};
