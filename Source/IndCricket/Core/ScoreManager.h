// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ScoreManager.generated.h"

class ACricketGameMode;
class ACricketBall;
class ACricketPitch;

/**
 * ScoreManager — Analyzes ball trajectory to award runs based on timing, power, and boundaries.
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INDCRICKET_API UScoreManager : public UActorComponent
{
	GENERATED_BODY()

public:
	UScoreManager();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Scoring")
	void RegisterBall(ACricketBall* Ball, ACricketPitch* Pitch);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<ACricketGameMode> GameMode;

	UPROPERTY()
	TObjectPtr<ACricketBall> CurrentBall;

	UPROPERTY()
	TObjectPtr<ACricketPitch> FieldPitch;

	bool bBallInPlay = false;

	void ProcessScore(int32 Runs);
};
