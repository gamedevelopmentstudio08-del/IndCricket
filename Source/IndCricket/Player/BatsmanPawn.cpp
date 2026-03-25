// Copyright IndCricket. All Rights Reserved.

#include "BatsmanPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"

ABatsmanPawn::ABatsmanPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	// Root capsule
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	CapsuleComp->InitCapsuleSize(34.f, 88.f);
	RootComponent = CapsuleComp;

	// Batsman mesh
	BatsmanMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BatsmanMesh"));
	BatsmanMesh->SetupAttachment(RootComponent);
	BatsmanMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));

	// Camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.f;
	CameraBoom->SetRelativeRotation(FRotator(-20.f, 0.f, 0.f));
	CameraBoom->bUsePawnControlRotation = false;

	// Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom);

	InitializeShotConfigs();
}

void ABatsmanPawn::BeginPlay()
{
	Super::BeginPlay();
}

void ABatsmanPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABatsmanPawn::InitializeShotConfigs()
{
	// Straight Drive
	{
		FShotConfig Config;
		Config.ShotType = EShotType::StraightDrive;
		Config.BasePower = 1.0f;
		Config.TimingWindow = 0.12f;
		Config.HitDirection = FVector(1.f, 0.f, 0.3f);
		Config.LaunchAngle = 15.f;
		Config.EdgeRisk = 0.08f;
		ShotConfigs.Add(EShotType::StraightDrive, Config);
	}

	// Cover Drive
	{
		FShotConfig Config;
		Config.ShotType = EShotType::CoverDrive;
		Config.BasePower = 0.9f;
		Config.TimingWindow = 0.14f;
		Config.HitDirection = FVector(0.7f, 0.7f, 0.2f);
		Config.LaunchAngle = 10.f;
		Config.EdgeRisk = 0.12f;
		ShotConfigs.Add(EShotType::CoverDrive, Config);
	}

	// Pull Shot
	{
		FShotConfig Config;
		Config.ShotType = EShotType::PullShot;
		Config.BasePower = 1.2f;
		Config.TimingWindow = 0.10f;
		Config.HitDirection = FVector(-0.3f, -0.8f, 0.5f);
		Config.LaunchAngle = 25.f;
		Config.EdgeRisk = 0.15f;
		ShotConfigs.Add(EShotType::PullShot, Config);
	}

	// Cut Shot
	{
		FShotConfig Config;
		Config.ShotType = EShotType::CutShot;
		Config.BasePower = 0.85f;
		Config.TimingWindow = 0.13f;
		Config.HitDirection = FVector(0.2f, 0.9f, 0.1f);
		Config.LaunchAngle = 5.f;
		Config.EdgeRisk = 0.18f;
		ShotConfigs.Add(EShotType::CutShot, Config);
	}

	// Sweep
	{
		FShotConfig Config;
		Config.ShotType = EShotType::Sweep;
		Config.BasePower = 0.8f;
		Config.TimingWindow = 0.11f;
		Config.HitDirection = FVector(0.1f, -0.9f, 0.15f);
		Config.LaunchAngle = 8.f;
		Config.EdgeRisk = 0.20f;
		ShotConfigs.Add(EShotType::Sweep, Config);
	}

	// Loft
	{
		FShotConfig Config;
		Config.ShotType = EShotType::Loft;
		Config.BasePower = 1.5f;
		Config.TimingWindow = 0.08f;
		Config.HitDirection = FVector(0.6f, 0.f, 0.8f);
		Config.LaunchAngle = 45.f;
		Config.EdgeRisk = 0.25f;
		ShotConfigs.Add(EShotType::Loft, Config);
	}

	// Defensive Block
	{
		FShotConfig Config;
		Config.ShotType = EShotType::DefensiveBlock;
		Config.BasePower = 0.1f;
		Config.TimingWindow = 0.20f;
		Config.HitDirection = FVector(0.3f, 0.f, 0.f);
		Config.LaunchAngle = 0.f;
		Config.EdgeRisk = 0.03f;
		ShotConfigs.Add(EShotType::DefensiveBlock, Config);
	}
}

void ABatsmanPawn::PlayShot(EShotType ShotType, float Power)
{
	if (bIsPlayingShot)
		return;

	bIsPlayingShot = true;
	CurrentShotType = ShotType;
	ShotStartTime = GetWorld()->GetTimeSeconds();

	// Play the animation montage for this shot
	if (const FShotConfig* Config = ShotConfigs.Find(ShotType))
	{
		if (Config->ShotMontage && BatsmanMesh->GetAnimInstance())
		{
			BatsmanMesh->GetAnimInstance()->Montage_Play(Config->ShotMontage, 1.0f);
		}
	}
}

float ABatsmanPawn::EvaluateTiming(float BallArrivalTime)
{
	// How close the shot was to the ball arrival
	float TimeDiff = FMath::Abs(ShotStartTime - BallArrivalTime);

	const FShotConfig* Config = ShotConfigs.Find(CurrentShotType);
	if (!Config)
		return 0.f;

	// Perfect = 1.0, complete miss = 0.0
	float Quality = FMath::Clamp(1.0f - (TimeDiff / Config->TimingWindow), 0.f, 1.0f);

	if (Quality <= 0.05f)
	{
		// Complete miss
		OnBatMiss.Broadcast();
		return 0.f;
	}

	return Quality;
}

FVector ABatsmanPawn::CalculateHitDirection(EShotType ShotType, float TimingQuality, float Power) const
{
	const FShotConfig* Config = ShotConfigs.Find(ShotType);
	if (!Config)
		return FVector::ForwardVector;

	FVector Direction = Config->HitDirection;

	// Poor timing = deviate from intended direction
	float Deviation = (1.0f - TimingQuality) * 45.f;
	float RandomAngle = FMath::RandRange(-Deviation, Deviation);
	Direction = Direction.RotateAngleAxis(RandomAngle, FVector::UpVector);

	// Apply power scaling
	float FinalPower = Config->BasePower * Power * TimingQuality;
	Direction *= FinalPower;

	// Adjust launch angle
	Direction.Z = FMath::Tan(FMath::DegreesToRadians(Config->LaunchAngle)) * TimingQuality * Power;

	return Direction;
}

bool ABatsmanPawn::IsEdge(EShotType ShotType, float TimingQuality) const
{
	const FShotConfig* Config = ShotConfigs.Find(ShotType);
	if (!Config)
		return false;

	// Edge chance increases with poor timing
	float EdgeChance = Config->EdgeRisk * (1.0f - TimingQuality) * 3.0f;
	EdgeChance = FMath::Clamp(EdgeChance, 0.f, 0.8f);

	return FMath::FRand() < EdgeChance;
}

void ABatsmanPawn::ResetStance()
{
	bIsPlayingShot = false;
	CurrentShotType = EShotType::DefensiveBlock;
}
