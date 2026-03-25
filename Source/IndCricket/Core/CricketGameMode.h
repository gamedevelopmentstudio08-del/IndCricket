// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CricketGameMode.generated.h"

/** Match phases */
UENUM(BlueprintType)
enum class EMatchPhase : uint8
{
	PreMatch		UMETA(DisplayName = "Pre Match"),
	Toss			UMETA(DisplayName = "Toss"),
	Innings1		UMETA(DisplayName = "First Innings"),
	InningsBreak	UMETA(DisplayName = "Innings Break"),
	Innings2		UMETA(DisplayName = "Second Innings"),
	Result			UMETA(DisplayName = "Result")
};

/** Dismissal types */
UENUM(BlueprintType)
enum class EDismissalType : uint8
{
	NotOut			UMETA(DisplayName = "Not Out"),
	Bowled			UMETA(DisplayName = "Bowled"),
	Caught			UMETA(DisplayName = "Caught"),
	LBW				UMETA(DisplayName = "LBW"),
	RunOut			UMETA(DisplayName = "Run Out"),
	HitWicket		UMETA(DisplayName = "Hit Wicket")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMatchPhaseChanged, EMatchPhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverCompleted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWicketFallen, EDismissalType, DismissalType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMatchEnded);

/**
 * CricketGameMode — Controls match flow, innings, overs, and win conditions.
 */
UCLASS()
class INDCRICKET_API ACricketGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACricketGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ── Match Configuration ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Match")
	int32 TotalOvers = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Match")
	int32 TotalWickets = 10;

	// ── Match State ──
	UPROPERTY(BlueprintReadOnly, Category = "Match")
	EMatchPhase CurrentPhase = EMatchPhase::PreMatch;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 CurrentInnings = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 CurrentOver = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 CurrentBall = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 Innings1Score = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 Innings1Wickets = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 Innings2Score = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 Innings2Wickets = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 TargetScore = 0;

	// ── Delegates ──
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnMatchPhaseChanged OnMatchPhaseChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnOverCompleted OnOverCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnWicketFallen OnWicketFallen;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnMatchEnded OnMatchEnded;

	// ── Match Control ──
	UFUNCTION(BlueprintCallable, Category = "Match")
	void StartMatch();

	UFUNCTION(BlueprintCallable, Category = "Match")
	void StartInnings();

	UFUNCTION(BlueprintCallable, Category = "Match")
	void DeliverBall();

	UFUNCTION(BlueprintCallable, Category = "Match")
	void RegisterRuns(int32 Runs);

	UFUNCTION(BlueprintCallable, Category = "Match")
	void RegisterWicket(EDismissalType DismissalType);

	UFUNCTION(BlueprintCallable, Category = "Match")
	void EndOver();

	UFUNCTION(BlueprintCallable, Category = "Match")
	void EndInnings();

	UFUNCTION(BlueprintCallable, Category = "Match")
	void CheckMatchResult();

	UFUNCTION(BlueprintPure, Category = "Match")
	bool IsInningsOver() const;

	UFUNCTION(BlueprintPure, Category = "Match")
	float GetCurrentRunRate() const;

	UFUNCTION(BlueprintPure, Category = "Match")
	float GetRequiredRunRate() const;

	UFUNCTION(BlueprintPure, Category = "Match")
	int32 GetBallsRemaining() const;

	UFUNCTION(BlueprintPure, Category = "Match")
	FString GetMatchResultText() const;

private:
	void SetMatchPhase(EMatchPhase NewPhase);
	void SpawnGameActors();

	float BallDeliveryTimer = 0.f;
	bool bWaitingForDelivery = false;

	UPROPERTY(EditDefaultsOnly, Category = "Timing")
	float TimeBetweenDeliveries = 3.0f;
};
