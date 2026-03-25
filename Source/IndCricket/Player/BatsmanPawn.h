// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BatsmanPawn.generated.h"

class USkeletalMeshComponent;
class UAnimMontage;
class UCapsuleComponent;
class UCameraComponent;
class USpringArmComponent;

/** Available shot types */
UENUM(BlueprintType)
enum class EShotType : uint8
{
	StraightDrive	UMETA(DisplayName = "Straight Drive"),
	CoverDrive		UMETA(DisplayName = "Cover Drive"),
	PullShot		UMETA(DisplayName = "Pull Shot"),
	CutShot			UMETA(DisplayName = "Cut Shot"),
	Sweep			UMETA(DisplayName = "Sweep"),
	Loft			UMETA(DisplayName = "Loft"),
	DefensiveBlock	UMETA(DisplayName = "Defensive Block")
};

/** Shot configuration */
USTRUCT(BlueprintType)
struct FShotConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EShotType ShotType = EShotType::StraightDrive;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BasePower = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimingWindow = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector HitDirection = FVector::ForwardVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LaunchAngle = 15.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EdgeRisk = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> ShotMontage = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnBatContact, EShotType, ShotType, float, TimingQuality, FVector, HitDirection);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBatMiss);

/**
 * BatsmanPawn — Player-controlled batsman with shot mechanics.
 */
UCLASS()
class INDCRICKET_API ABatsmanPawn : public APawn
{
	GENERATED_BODY()

public:
	ABatsmanPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ── Components ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> CapsuleComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USkeletalMeshComponent> BatsmanMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> FollowCamera;

	// ── Shot Configurations ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shots")
	TMap<EShotType, FShotConfig> ShotConfigs;

	// ── Events ──
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBatContact OnBatContact;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBatMiss OnBatMiss;

	// ── Shot Execution ──
	UFUNCTION(BlueprintCallable, Category = "Batting")
	void PlayShot(EShotType ShotType, float Power);

	UFUNCTION(BlueprintCallable, Category = "Batting")
	float EvaluateTiming(float BallArrivalTime);

	UFUNCTION(BlueprintPure, Category = "Batting")
	FVector CalculateHitDirection(EShotType ShotType, float TimingQuality, float Power) const;

	UFUNCTION(BlueprintPure, Category = "Batting")
	bool IsEdge(EShotType ShotType, float TimingQuality) const;

	UFUNCTION(BlueprintCallable, Category = "Batting")
	void ResetStance();

	// ── State ──
	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsPlayingShot = false;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	float ShotStartTime = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	EShotType CurrentShotType = EShotType::DefensiveBlock;

private:
	void InitializeShotConfigs();
};
