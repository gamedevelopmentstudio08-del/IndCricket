// Copyright IndCricket. All Rights Reserved.

#include "CricketAnimInstance.h"

void UCricketAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	APawn* Owner = TryGetPawnOwner();
	if (Owner)
	{
		BatsmanPawn = Cast<ABatsmanPawn>(Owner);
		if (BatsmanPawn)
		{
			bIsBatsman = true;
		}

		BowlerPawn = Cast<ABowlerPawn>(Owner);
		if (BowlerPawn)
		{
			bIsBowler = true;
		}
	}
}

void UCricketAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (bIsBatsman && BatsmanPawn)
	{
		bIsPlayingShot = BatsmanPawn->bIsPlayingShot;
	}

	if (bIsBowler && BowlerPawn)
	{
		bIsBowling = BowlerPawn->bIsBowling;
		MoveSpeed = BowlerPawn->GetVelocity().Size();
	}
}
