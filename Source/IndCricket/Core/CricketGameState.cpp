// Copyright IndCricket. All Rights Reserved.

#include "CricketGameState.h"
#include "Net/UnrealNetwork.h"

ACricketGameState::ACricketGameState()
{
	bReplicates = true;
}

void ACricketGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACricketGameState, TotalRuns);
	DOREPLIFETIME(ACricketGameState, TotalWickets);
	DOREPLIFETIME(ACricketGameState, CurrentOverNumber);
	DOREPLIFETIME(ACricketGameState, CurrentBallNumber);
	DOREPLIFETIME(ACricketGameState, CurrentInningsNumber);
	DOREPLIFETIME(ACricketGameState, Innings1FinalScore);
	DOREPLIFETIME(ACricketGameState, TargetScore);
	DOREPLIFETIME(ACricketGameState, CurrentRunRate);
	DOREPLIFETIME(ACricketGameState, RequiredRunRate);
	DOREPLIFETIME(ACricketGameState, LastBallRuns);
	DOREPLIFETIME(ACricketGameState, LastBallResult);
}

void ACricketGameState::UpdateScore(int32 Runs, int32 Wickets, int32 Over, int32 Ball, int32 Innings)
{
	TotalRuns = Runs;
	TotalWickets = Wickets;
	CurrentOverNumber = Over;
	CurrentBallNumber = Ball;
	CurrentInningsNumber = Innings;

	// Calculate run rate
	int32 TotalBalls = Over * 6 + Ball;
	if (TotalBalls > 0)
	{
		CurrentRunRate = (float)Runs / ((float)TotalBalls / 6.f);
	}

	// Calculate required run rate for 2nd innings
	if (Innings == 2 && TargetScore > 0)
	{
		int32 RunsNeeded = TargetScore - Runs;
		// Assuming TotalOvers is accessible — we store it
		int32 BallsLeft = FMath::Max(1, (Over * 6 + Ball));
		RequiredRunRate = (float)RunsNeeded / ((float)BallsLeft / 6.f);
	}

	OnScoreUpdated.Broadcast();
}

void ACricketGameState::SetLastBallResult(int32 Runs, const FString& ResultText)
{
	LastBallRuns = Runs;
	LastBallResult = ResultText;
}

FString ACricketGameState::GetScoreString() const
{
	return FString::Printf(TEXT("%d/%d"), TotalRuns, TotalWickets);
}

FString ACricketGameState::GetOversString() const
{
	return FString::Printf(TEXT("%d.%d"), CurrentOverNumber, CurrentBallNumber);
}

void ACricketGameState::OnRep_Score()
{
	OnScoreUpdated.Broadcast();
}
