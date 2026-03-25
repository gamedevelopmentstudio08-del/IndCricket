// Copyright IndCricket. All Rights Reserved.

#include "BowlingAIComponent.h"

UBowlingAIComponent::UBowlingAIComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UBowlingAIComponent::BeginPlay()
{
	Super::BeginPlay();
}

EDeliveryType UBowlingAIComponent::DecideNextDelivery()
{
	float Rand = FMath::FRand();

	switch (DifficultyLevel)
	{
		case EAIDifficulty::Easy:
			// 80% Fast Straight, 20% Spin
			if (Rand < 0.8f) return EDeliveryType::FastStraight;
			return (FMath::RandBool()) ? EDeliveryType::OffSpin : EDeliveryType::LegSpin;

		case EAIDifficulty::Medium:
			// Mix of straight, swing, spin
			if (Rand < 0.4f) return EDeliveryType::FastStraight;
			if (Rand < 0.6f) return EDeliveryType::InSwing;
			if (Rand < 0.8f) return EDeliveryType::OutSwing;
			return EDeliveryType::OffSpin;

		case EAIDifficulty::Hard:
			// High chance of yorkers/bouncers/swing
			if (Rand < 0.3f) return EDeliveryType::InSwing;
			if (Rand < 0.6f) return EDeliveryType::OutSwing;
			if (Rand < 0.8f) return EDeliveryType::Yorker;
			return EDeliveryType::Bouncer;

		case EAIDifficulty::Pro:
			// Unpredictable + Slower balls
			if (Rand < 0.2f) return EDeliveryType::Yorker;
			if (Rand < 0.4f) return EDeliveryType::Bouncer;
			if (Rand < 0.6f) return EDeliveryType::SlowerBall;
			return GetRandomDelivery();
	}

	return EDeliveryType::FastStraight;
}

EDeliveryType UBowlingAIComponent::GetRandomDelivery() const
{
	uint8 RandInt = FMath::RandRange(0, (uint8)EDeliveryType::SlowerBall);
	return (EDeliveryType)RandInt;
}
