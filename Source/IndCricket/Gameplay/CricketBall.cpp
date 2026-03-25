// Copyright IndCricket. All Rights Reserved.

#include "CricketBall.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Net/UnrealNetwork.h"

ACricketBall::ACricketBall()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	AActor::SetReplicateMovement(true);

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComp->InitSphereRadius(4.0f); // 4cm ~ cricket ball
	CollisionComp->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	RootComponent = CollisionComp;

	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
	BallMesh->SetupAttachment(RootComponent);
	BallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = true;
	ProjectileMovement->Bounciness = 0.6f;
	ProjectileMovement->Friction = 0.4f;
	ProjectileMovement->ProjectileGravityScale = 1.0f;
	ProjectileMovement->InitialSpeed = 0.f; // Set during Initialization

	ProjectileMovement->OnProjectileBounce.AddDynamic(this, &ACricketBall::OnBounce);
}

void ACricketBall::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACricketBall, bHasBounced);
	DOREPLIFETIME(ACricketBall, bHasBeenHit);
}

void ACricketBall::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
}

void ACricketBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bHasBounced && !bHasBeenHit)
	{
		ApplyPreBounceTrajectory(DeltaTime);
	}
}

void ACricketBall::InitializeDelivery(EDeliveryType Type)
{
	DeliveryType = Type;
	bHasBounced = false;
	bHasBeenHit = false;

	// Set speed based on type (Unreal Units/sec, roughly cm/s)
	// 140 km/h = ~3888 cm/s
	float Speed = 3500.f;
	TargetPitchLocation = StartLocation + FVector(1500.f, 0.f, -100.f); // Base pitch target forward relative to bowler

	switch (Type)
	{
		case EDeliveryType::FastStraight: Speed = 3800.f; break;
		case EDeliveryType::InSwing:      Speed = 3500.f; break;
		case EDeliveryType::OutSwing:     Speed = 3500.f; break;
		case EDeliveryType::LegSpin:      Speed = 2200.f; break;
		case EDeliveryType::OffSpin:      Speed = 2200.f; break;
		case EDeliveryType::Yorker:       Speed = 3900.f; TargetPitchLocation.X += 500.f; break;
		case EDeliveryType::Bouncer:      Speed = 3800.f; TargetPitchLocation.X -= 500.f; break;
		case EDeliveryType::SlowerBall:   Speed = 2500.f; break;
	}

	FVector LaunchVelocity = (TargetPitchLocation - StartLocation).GetSafeNormal() * Speed;
	ProjectileMovement->Velocity = LaunchVelocity;
}

void ACricketBall::ApplyPreBounceTrajectory(float DeltaTime)
{
	TimeSinceLaunch += DeltaTime;

	// Apply lateral drift for swing deliveries
	if (DeliveryType == EDeliveryType::InSwing)
	{
		ProjectileMovement->Velocity += FVector(0.f, -50.f * DeltaTime, 0.f);
	}
	else if (DeliveryType == EDeliveryType::OutSwing)
	{
		ProjectileMovement->Velocity += FVector(0.f, 50.f * DeltaTime, 0.f);
	}
}

void ACricketBall::OnBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity)
{
	if (!bHasBounced)
	{
		bHasBounced = true;
		ApplyPitchDeviation(ImpactResult);
	}
}

void ACricketBall::ApplyPitchDeviation(const FHitResult& ImpactResult)
{
	// Simulate spin turn off the pitch
	FVector Vel = ProjectileMovement->Velocity;

	if (DeliveryType == EDeliveryType::LegSpin)
	{
		Vel = Vel.RotateAngleAxis(15.f, FVector::UpVector); // Turn outwards for RHB
		Vel *= 0.9f; // Loss of pace
	}
	else if (DeliveryType == EDeliveryType::OffSpin)
	{
		Vel = Vel.RotateAngleAxis(-15.f, FVector::UpVector); // Turn inwards for RHB
		Vel *= 0.9f;
	}

	ProjectileMovement->Velocity = Vel;
}

void ACricketBall::ApplyBatHit(FVector HitDirection, float Power)
{
	bHasBeenHit = true;
	ProjectileMovement->Velocity = HitDirection;
	ProjectileMovement->Bounciness = 0.5f; // Bat bounce
}
