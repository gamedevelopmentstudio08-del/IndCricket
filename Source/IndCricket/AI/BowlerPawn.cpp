// Copyright IndCricket. All Rights Reserved.

#include "BowlerPawn.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"
#include "../Gameplay/CricketBall.h"

ABowlerPawn::ABowlerPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	BowlerMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BowlerMesh"));
	RootComponent = BowlerMesh;
}

void ABowlerPawn::BeginPlay()
{
	Super::BeginPlay();
}

void ABowlerPawn::StartRunUp(EDeliveryType DeliveryType)
{
	if (bIsBowling)
		return;

	bIsBowling = true;
	CurrentDeliveryType = DeliveryType;

	if (TObjectPtr<UAnimMontage>* MontagePtr = DeliveryMontages.Find(DeliveryType))
	{
		if (UAnimMontage* Montage = *MontagePtr)
		{
			if (UAnimInstance* AnimInst = BowlerMesh->GetAnimInstance())
			{
				AnimInst->Montage_Play(Montage);
				return;
			}
		}
	}

	// Fallback if no animation found
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &ABowlerPawn::ReleaseBall, 1.5f, false);
}

void ABowlerPawn::ReleaseBall()
{
	if (!BallClass || !GetWorld())
		return;

	FVector SpawnLoc = BowlerMesh->GetSocketLocation(BallReleaseSocketName);
	FRotator SpawnRot = BowlerMesh->GetComponentRotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (ACricketBall* Ball = GetWorld()->SpawnActor<ACricketBall>(BallClass, SpawnLoc, SpawnRot, SpawnParams))
	{
		Ball->InitializeDelivery(CurrentDeliveryType);
	}

	OnBallReleased.Broadcast();

	// Reset after follow through
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &ABowlerPawn::ResetBowler, 2.0f, false);
}

void ABowlerPawn::ResetBowler()
{
	bIsBowling = false;
}
