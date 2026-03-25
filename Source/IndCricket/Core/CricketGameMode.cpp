// Copyright IndCricket. All Rights Reserved.

#include "CricketGameMode.h"
#include "CricketGameState.h"
#include "CricketPlayerController.h"
#include "CricketPlayerState.h"
#include "Kismet/GameplayStatics.h"

ACricketGameMode::ACricketGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	// Set default classes
	GameStateClass = ACricketGameState::StaticClass();
	PlayerControllerClass = ACricketPlayerController::StaticClass();
	PlayerStateClass = ACricketPlayerState::StaticClass();
}

void ACricketGameMode::BeginPlay()
{
	Super::BeginPlay();
}

void ACricketGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bWaitingForDelivery)
	{
		BallDeliveryTimer -= DeltaTime;
		if (BallDeliveryTimer <= 0.f)
		{
			bWaitingForDelivery = false;
			DeliverBall();
		}
	}
}

void ACricketGameMode::StartMatch()
{
	CurrentInnings = 1;
	CurrentOver = 0;
	CurrentBall = 0;
	Innings1Score = 0;
	Innings1Wickets = 0;
	Innings2Score = 0;
	Innings2Wickets = 0;
	TargetScore = 0;

	SetMatchPhase(EMatchPhase::Innings1);
	SpawnGameActors();
	StartInnings();
}

void ACricketGameMode::StartInnings()
{
	CurrentOver = 0;
	CurrentBall = 0;

	if (CurrentInnings == 2)
	{
		TargetScore = Innings1Score + 1;
	}

	// Schedule first delivery
	bWaitingForDelivery = true;
	BallDeliveryTimer = TimeBetweenDeliveries;

	// Update game state
	if (ACricketGameState* GS = GetGameState<ACricketGameState>())
	{
		GS->UpdateScore(
			CurrentInnings == 1 ? Innings1Score : Innings2Score,
			CurrentInnings == 1 ? Innings1Wickets : Innings2Wickets,
			CurrentOver, CurrentBall, CurrentInnings
		);
	}
}

void ACricketGameMode::DeliverBall()
{
	CurrentBall++;

	// Notify game state
	if (ACricketGameState* GS = GetGameState<ACricketGameState>())
	{
		GS->OnBallDelivered.Broadcast();
	}
}

void ACricketGameMode::RegisterRuns(int32 Runs)
{
	if (CurrentInnings == 1)
	{
		Innings1Score += Runs;
	}
	else
	{
		Innings2Score += Runs;
	}

	// Update game state
	if (ACricketGameState* GS = GetGameState<ACricketGameState>())
	{
		GS->UpdateScore(
			CurrentInnings == 1 ? Innings1Score : Innings2Score,
			CurrentInnings == 1 ? Innings1Wickets : Innings2Wickets,
			CurrentOver, CurrentBall, CurrentInnings
		);
	}

	// Check if target reached in 2nd innings
	if (CurrentInnings == 2 && Innings2Score >= TargetScore)
	{
		SetMatchPhase(EMatchPhase::Result);
		OnMatchEnded.Broadcast();
		return;
	}

	// Check if over is complete
	if (CurrentBall >= 6)
	{
		EndOver();
	}
	else
	{
		// Next delivery
		bWaitingForDelivery = true;
		BallDeliveryTimer = TimeBetweenDeliveries;
	}
}

void ACricketGameMode::RegisterWicket(EDismissalType DismissalType)
{
	if (CurrentInnings == 1)
	{
		Innings1Wickets++;
	}
	else
	{
		Innings2Wickets++;
	}

	OnWicketFallen.Broadcast(DismissalType);

	// Update game state
	if (ACricketGameState* GS = GetGameState<ACricketGameState>())
	{
		GS->UpdateScore(
			CurrentInnings == 1 ? Innings1Score : Innings2Score,
			CurrentInnings == 1 ? Innings1Wickets : Innings2Wickets,
			CurrentOver, CurrentBall, CurrentInnings
		);
	}

	if (IsInningsOver())
	{
		EndInnings();
		return;
	}

	// Check if over is complete
	if (CurrentBall >= 6)
	{
		EndOver();
	}
	else
	{
		bWaitingForDelivery = true;
		BallDeliveryTimer = TimeBetweenDeliveries;
	}
}

void ACricketGameMode::EndOver()
{
	CurrentOver++;
	CurrentBall = 0;

	OnOverCompleted.Broadcast();

	if (IsInningsOver())
	{
		EndInnings();
	}
	else
	{
		bWaitingForDelivery = true;
		BallDeliveryTimer = TimeBetweenDeliveries;
	}
}

void ACricketGameMode::EndInnings()
{
	if (CurrentInnings == 1)
	{
		SetMatchPhase(EMatchPhase::InningsBreak);
		CurrentInnings = 2;

		// Auto-start 2nd innings after a short delay
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(TimerHandle, [this]()
		{
			SetMatchPhase(EMatchPhase::Innings2);
			StartInnings();
		}, 3.0f, false);
	}
	else
	{
		SetMatchPhase(EMatchPhase::Result);
		OnMatchEnded.Broadcast();
	}
}

void ACricketGameMode::CheckMatchResult()
{
	// Called from UI or externally
	SetMatchPhase(EMatchPhase::Result);
	OnMatchEnded.Broadcast();
}

bool ACricketGameMode::IsInningsOver() const
{
	int32 Wickets = (CurrentInnings == 1) ? Innings1Wickets : Innings2Wickets;

	if (Wickets >= TotalWickets)
		return true;

	if (CurrentOver >= TotalOvers && CurrentBall >= 6)
		return true;

	// 2nd innings: target reached
	if (CurrentInnings == 2 && Innings2Score >= TargetScore)
		return true;

	return false;
}

float ACricketGameMode::GetCurrentRunRate() const
{
	int32 Score = (CurrentInnings == 1) ? Innings1Score : Innings2Score;
	int32 TotalBalls = CurrentOver * 6 + CurrentBall;

	if (TotalBalls <= 0)
		return 0.f;

	return (float)Score / ((float)TotalBalls / 6.f);
}

float ACricketGameMode::GetRequiredRunRate() const
{
	if (CurrentInnings != 2 || TargetScore <= 0)
		return 0.f;

	int32 RunsNeeded = TargetScore - Innings2Score;
	int32 BallsLeft = GetBallsRemaining();

	if (BallsLeft <= 0)
		return 999.f;

	return (float)RunsNeeded / ((float)BallsLeft / 6.f);
}

int32 ACricketGameMode::GetBallsRemaining() const
{
	return (TotalOvers * 6) - (CurrentOver * 6 + CurrentBall);
}

FString ACricketGameMode::GetMatchResultText() const
{
	if (CurrentPhase != EMatchPhase::Result)
		return TEXT("Match in progress");

	if (Innings2Score >= TargetScore)
	{
		int32 WicketsLeft = TotalWickets - Innings2Wickets;
		return FString::Printf(TEXT("Batting team wins by %d wickets!"), WicketsLeft);
	}
	else
	{
		int32 RunDiff = Innings1Score - Innings2Score;
		return FString::Printf(TEXT("Bowling team wins by %d runs!"), RunDiff);
	}
}

void ACricketGameMode::SetMatchPhase(EMatchPhase NewPhase)
{
	CurrentPhase = NewPhase;
	OnMatchPhaseChanged.Broadcast(NewPhase);
}

void ACricketGameMode::SpawnGameActors()
{
	// Spawn pitch, wickets, batsman, bowler — positions set in Blueprint/Level
	// The level should have these actors placed, or we spawn them here
	// For now, we rely on level-placed actors
}
