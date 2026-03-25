// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ScoreboardWidget.generated.h"

class UTextBlock;
class ACricketGameState;

/**
 * ScoreboardWidget — Displays live match score.
 */
UCLASS()
class INDCRICKET_API UScoreboardWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> OversText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RunRateText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TargetText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LastBallText;

	UFUNCTION()
	void UpdateScoreDisplay();

private:
	UPROPERTY()
	TObjectPtr<ACricketGameState> GameState;
};
