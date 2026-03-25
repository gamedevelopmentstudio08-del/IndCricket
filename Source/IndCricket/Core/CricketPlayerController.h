// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "CricketPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

/** Shot direction from swipe */
UENUM(BlueprintType)
enum class EShotDirection : uint8
{
	None			UMETA(DisplayName = "None"),
	StraightDrive	UMETA(DisplayName = "Straight Drive"),
	CoverDrive		UMETA(DisplayName = "Cover Drive"),
	PullShot		UMETA(DisplayName = "Pull Shot"),
	CutShot			UMETA(DisplayName = "Cut Shot"),
	Sweep			UMETA(DisplayName = "Sweep"),
	Loft			UMETA(DisplayName = "Loft"),
	Defense			UMETA(DisplayName = "Defense")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnShotPlayed, EShotDirection, Direction, float, Power);

/**
 * CricketPlayerController — Handles touch/swipe input and translates to shot commands.
 */
UCLASS()
class INDCRICKET_API ACricketPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ACricketPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void Tick(float DeltaTime) override;

	// ── Input Actions (set in Blueprint) ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> CricketMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> TouchAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SwipeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

	// ── Events ──
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnShotPlayed OnShotPlayed;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Input")
	EShotDirection DetermineShotDirection(FVector2D SwipeVector) const;

	UFUNCTION(BlueprintCallable, Category = "Input")
	float CalculateShotPower(FVector2D SwipeVector) const;

	UFUNCTION(BlueprintCallable, Category = "Game")
	void PauseGame();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void ResumeGame();

protected:
	// Input callbacks
	void OnTouchStarted(const FInputActionValue& Value);
	void OnTouchMoved(const FInputActionValue& Value);
	void OnTouchEnded(const FInputActionValue& Value);
	void OnPausePressed(const FInputActionValue& Value);

private:
	FVector2D TouchStartLocation;
	FVector2D TouchEndLocation;
	float TouchStartTime = 0.f;
	bool bIsTouching = false;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	float MinSwipeDistance = 50.f;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	float MaxSwipeTime = 0.5f;
};
