// Copyright IndCricket. All Rights Reserved.

#include "CricketPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"

ACricketPlayerController::ACricketPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
	bShowMouseCursor = false;
}

void ACricketPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Add Input Mapping Context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (CricketMappingContext)
		{
			Subsystem->AddMappingContext(CricketMappingContext, 0);
		}
	}
}

void ACricketPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (TouchAction)
		{
			EnhancedInput->BindAction(TouchAction, ETriggerEvent::Started, this,
				&ACricketPlayerController::OnTouchStarted);
			EnhancedInput->BindAction(TouchAction, ETriggerEvent::Triggered, this,
				&ACricketPlayerController::OnTouchMoved);
			EnhancedInput->BindAction(TouchAction, ETriggerEvent::Completed, this,
				&ACricketPlayerController::OnTouchEnded);
		}

		if (PauseAction)
		{
			EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this,
				&ACricketPlayerController::OnPausePressed);
		}
	}
}

void ACricketPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACricketPlayerController::OnTouchStarted(const FInputActionValue& Value)
{
	FVector2D TouchLoc = Value.Get<FVector2D>();
	TouchStartLocation = TouchLoc;
	TouchStartTime = GetWorld()->GetTimeSeconds();
	bIsTouching = true;
}

void ACricketPlayerController::OnTouchMoved(const FInputActionValue& Value)
{
	if (bIsTouching)
	{
		TouchEndLocation = Value.Get<FVector2D>();
	}
}

void ACricketPlayerController::OnTouchEnded(const FInputActionValue& Value)
{
	if (!bIsTouching)
		return;

	bIsTouching = false;
	TouchEndLocation = Value.Get<FVector2D>();

	FVector2D SwipeVector = TouchEndLocation - TouchStartLocation;
	float SwipeDistance = SwipeVector.Size();
	float SwipeTime = GetWorld()->GetTimeSeconds() - TouchStartTime;

	// Must be a quick enough swipe with enough distance
	if (SwipeDistance >= MinSwipeDistance && SwipeTime <= MaxSwipeTime)
	{
		EShotDirection Direction = DetermineShotDirection(SwipeVector);
		float Power = CalculateShotPower(SwipeVector);

		OnShotPlayed.Broadcast(Direction, Power);
	}
	else if (SwipeDistance < MinSwipeDistance)
	{
		// Tap = defensive block
		OnShotPlayed.Broadcast(EShotDirection::Defense, 0.2f);
	}
}

void ACricketPlayerController::OnPausePressed(const FInputActionValue& Value)
{
	PauseGame();
}

EShotDirection ACricketPlayerController::DetermineShotDirection(FVector2D SwipeVector) const
{
	// Normalize the swipe
	FVector2D Dir = SwipeVector.GetSafeNormal();

	// Angle in degrees (0 = right, 90 = up, 180 = left, -90 = down)
	float Angle = FMath::RadiansToDegrees(FMath::Atan2(-Dir.Y, Dir.X));

	// Up swipe (Loft) — angle between 60 and 120
	if (Angle >= 60.f && Angle <= 120.f)
		return EShotDirection::Loft;

	// Right swipe (Cover Drive) — angle between -30 and 30
	if (Angle >= -30.f && Angle <= 30.f)
		return EShotDirection::CoverDrive;

	// Left swipe (Pull Shot) — angle between 150 and 180 or -180 and -150
	if (Angle >= 150.f || Angle <= -150.f)
		return EShotDirection::PullShot;

	// Up-right (Straight Drive) — 30 to 60
	if (Angle > 30.f && Angle < 60.f)
		return EShotDirection::StraightDrive;

	// Down-right (Cut) — -60 to -30
	if (Angle >= -60.f && Angle < -30.f)
		return EShotDirection::CutShot;

	// Down (Sweep) — -120 to -60
	if (Angle >= -120.f && Angle < -60.f)
		return EShotDirection::Sweep;

	return EShotDirection::StraightDrive;
}

float ACricketPlayerController::CalculateShotPower(FVector2D SwipeVector) const
{
	float Distance = SwipeVector.Size();

	// Normalize power between 0.0 and 1.0 (max at 500px swipe)
	float Power = FMath::Clamp(Distance / 500.f, 0.1f, 1.0f);
	return Power;
}

void ACricketPlayerController::PauseGame()
{
	UGameplayStatics::SetGamePaused(GetWorld(), true);
}

void ACricketPlayerController::ResumeGame()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);
}
