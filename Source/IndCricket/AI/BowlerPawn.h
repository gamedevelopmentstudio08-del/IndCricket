// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BowlerPawn.generated.h"

class USkeletalMeshComponent;
class UAnimMontage;
class ACricketBall;

/** Type of ball delivery */
UENUM(BlueprintType)
enum class EDeliveryType : uint8
{
	FastStraight	UMETA(DisplayName = "Fast Straight"),
	InSwing			UMETA(DisplayName = "In-Swing"),
	OutSwing		UMETA(DisplayName = "Out-Swing"),
	LegSpin			UMETA(DisplayName = "Leg Spin"),
	OffSpin			UMETA(DisplayName = "Off Spin"),
	Yorker			UMETA(DisplayName = "Yorker"),
	Bouncer			UMETA(DisplayName = "Bouncer"),
	SlowerBall		UMETA(DisplayName = "Slower Ball")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBallReleased);

/**
 * BowlerPawn — AI controlled bowler that delivers the ball.
 */
UCLASS()
class INDCRICKET_API ABowlerPawn : public APawn
{
	GENERATED_BODY()

public:
	ABowlerPawn();

	virtual void BeginPlay() override;

	// ── Components ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USkeletalMeshComponent> BowlerMesh;

	// ── Bowling Settings ──
	UPROPERTY(EditDefaultsOnly, Category = "Bowling")
	TSubclassOf<ACricketBall> BallClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bowling")
	TMap<EDeliveryType, TObjectPtr<UAnimMontage>> DeliveryMontages;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bowling")
	FName BallReleaseSocketName = "Hand_R_Socket";

	// ── State ──
	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsBowling = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	EDeliveryType CurrentDeliveryType = EDeliveryType::FastStraight;

	// ── Events ──
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBallReleased OnBallReleased;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Bowling")
	void StartRunUp(EDeliveryType DeliveryType);

	// Called via AnimNotify in the bowling montage
	UFUNCTION(BlueprintCallable, Category = "Bowling")
	void ReleaseBall();

	UFUNCTION(BlueprintCallable, Category = "Bowling")
	void ResetBowler();
};
