// Copyright IndCricket. All Rights Reserved.

#include "ScoreManager.h"
#include "CricketGameMode.h"
#include "../Gameplay/CricketBall.h"
#include "../Gameplay/CricketPitch.h"
#include "Kismet/GameplayStatics.h"

UScoreManager::UScoreManager()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UScoreManager::BeginPlay()
{
	Super::BeginPlay();
	GameMode = Cast<ACricketGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
}

void UScoreManager::RegisterBall(ACricketBall* Ball, ACricketPitch* Pitch)
{
	CurrentBall = Ball;
	FieldPitch = Pitch;
	bBallInPlay = true;
}

void UScoreManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bBallInPlay || !CurrentBall || !FieldPitch || !GameMode)
		return;

	// Check if ball was hit and went out of bounds
	if (CurrentBall->bHasBeenHit)
	{
		FVector Loc = CurrentBall->GetActorLocation();

		if (FieldPitch->IsBallOutOfBounds(Loc))
		{
			bool bIsSix = FieldPitch->IsSix(Loc, Loc.Z);
			int32 Runs = bIsSix ? 6 : 4;

			ProcessScore(Runs);
		}
		else
		{
			// Simulated running between wickets based on ball velocity / distance
			float Speed = CurrentBall->GetVelocity().Size();
			if (Speed < 100.f) // Ball stopped rolling
			{
				float Dist = FVector::Distance(Loc, FieldPitch->GetActorLocation());
				int32 Runs = 0;

				if (Dist > 4000.f) Runs = 3;
				else if (Dist > 2000.f) Runs = 2;
				else if (Dist > 500.f) Runs = 1;

				ProcessScore(Runs);
			}
		}
	}
	else
	{
		// Ball missed by batsman
		// Check if the ball passes the stumps line (X coord < -100)
		if (CurrentBall->GetActorLocation().X < -200.f)
		{
			// Dot ball
			ProcessScore(0);
		}
	}
}

void UScoreManager::ProcessScore(int32 Runs)
{
	bBallInPlay = false;

	if (GameMode)
	{
		GameMode->RegisterRuns(Runs);

		// Stop ball physics
		if (CurrentBall)
		{
			CurrentBall->Destroy();
			CurrentBall = nullptr;
		}
	}
}
