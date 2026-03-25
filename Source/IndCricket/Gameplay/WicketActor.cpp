// Copyright IndCricket. All Rights Reserved.

#include "WicketActor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CricketBall.h"
#include "Net/UnrealNetwork.h"

AWicketActor::AWicketActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->InitBoxExtent(FVector(15.f, 25.f, 40.f));
	HitBox->SetCollisionProfileName(TEXT("Trigger"));
	RootComponent = HitBox;

	// Stumps
	OffStump = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OffStump"));
	OffStump->SetupAttachment(RootComponent);
	OffStump->SetRelativeLocation(FVector(0.f, -12.f, -40.f));

	MiddleStump = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MiddleStump"));
	MiddleStump->SetupAttachment(RootComponent);
	MiddleStump->SetRelativeLocation(FVector(0.f, 0.f, -40.f));

	LegStump = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LegStump"));
	LegStump->SetupAttachment(RootComponent);
	LegStump->SetRelativeLocation(FVector(0.f, 12.f, -40.f));

	// Bails
	LeftBail = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftBail"));
	LeftBail->SetupAttachment(RootComponent);
	LeftBail->SetRelativeLocation(FVector(0.f, -6.f, 32.f));

	RightBail = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightBail"));
	RightBail->SetupAttachment(RootComponent);
	RightBail->SetRelativeLocation(FVector(0.f, 6.f, 32.f));

	HitBox->OnComponentBeginOverlap.AddDynamic(this, &AWicketActor::OnHitBoxOverlap);
}

void AWicketActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AWicketActor, bIsBroken);
}

void AWicketActor::BeginPlay()
{
	Super::BeginPlay();
	ResetWicket();
}

void AWicketActor::OnHitBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bIsBroken || !HasAuthority())
		return;

	if (ACricketBall* Ball = Cast<ACricketBall>(OtherActor))
	{
		BreakWicket(Ball->GetVelocity());
	}
}

void AWicketActor::BreakWicket(FVector HitVelocity)
{
	if (bIsBroken)
		return;

	bIsBroken = true;

	// Enable physics on bails and middle stump for visual effect
	LeftBail->SetSimulatePhysics(true);
	RightBail->SetSimulatePhysics(true);
	MiddleStump->SetSimulatePhysics(true);

	LeftBail->AddImpulse(HitVelocity * 0.1f, NAME_None, true);
	RightBail->AddImpulse(HitVelocity * 0.1f, NAME_None, true);
	MiddleStump->AddImpulse(HitVelocity * 0.5f, NAME_None, true);

	OnWicketBroken.Broadcast();
}

void AWicketActor::OnRep_bIsBroken()
{
	if (bIsBroken)
	{
		// Simulate physics on client
		LeftBail->SetSimulatePhysics(true);
		RightBail->SetSimulatePhysics(true);
		MiddleStump->SetSimulatePhysics(true);
	}
	else
	{
		ResetWicket();
	}
}

void AWicketActor::ResetWicket()
{
	bIsBroken = false;

	// Turn off physics and reset positions
	LeftBail->SetSimulatePhysics(false);
	RightBail->SetSimulatePhysics(false);
	MiddleStump->SetSimulatePhysics(false);

	LeftBail->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	RightBail->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	MiddleStump->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	LeftBail->SetRelativeLocation(FVector(0.f, -6.f, 32.f));
	RightBail->SetRelativeLocation(FVector(0.f, 6.f, 32.f));
	MiddleStump->SetRelativeLocation(FVector(0.f, 0.f, -40.f));

	LeftBail->SetRelativeRotation(FRotator::ZeroRotator);
	RightBail->SetRelativeRotation(FRotator::ZeroRotator);
	MiddleStump->SetRelativeRotation(FRotator::ZeroRotator);
}
