// Copyright IndCricket. All Rights Reserved.

#include "CricketPlayerState.h"
#include "Net/UnrealNetwork.h"

ACricketPlayerState::ACricketPlayerState()
{
	bReplicates = true;
}

void ACricketPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACricketPlayerState, RunsScored);
	DOREPLIFETIME(ACricketPlayerState, BallsFaced);
	DOREPLIFETIME(ACricketPlayerState, Fours);
	DOREPLIFETIME(ACricketPlayerState, Sixes);
	DOREPLIFETIME(ACricketPlayerState, bIsOut);
}

void ACricketPlayerState::AddRuns(int32 Runs)
{
	RunsScored += Runs;

	if (Runs == 4)
	{
		Fours++;
	}
	else if (Runs >= 6)
	{
		Sixes++;
	}
}

void ACricketPlayerState::IncrementBallsFaced()
{
	BallsFaced++;
}

void ACricketPlayerState::SetOut()
{
	bIsOut = true;
}

float ACricketPlayerState::GetStrikeRate() const
{
	if (BallsFaced <= 0)
		return 0.f;

	return ((float)RunsScored / (float)BallsFaced) * 100.f;
}

void ACricketPlayerState::ResetStats()
{
	RunsScored = 0;
	BallsFaced = 0;
	Fours = 0;
	Sixes = 0;
	bIsOut = false;
}
