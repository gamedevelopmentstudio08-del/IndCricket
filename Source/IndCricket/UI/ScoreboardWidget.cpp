// Copyright IndCricket. All Rights Reserved.

#include "ScoreboardWidget.h"
#include "Components/TextBlock.h"
#include "../Core/CricketGameState.h"
#include "Kismet/GameplayStatics.h"

void UScoreboardWidget::NativeConstruct()
{
	Super::NativeConstruct();

	GameState = Cast<ACricketGameState>(UGameplayStatics::GetGameState(GetWorld()));
	if (GameState)
	{
		GameState->OnScoreUpdated.AddDynamic(this, &UScoreboardWidget::UpdateScoreDisplay);
		UpdateScoreDisplay();
	}
}

void UScoreboardWidget::NativeDestruct()
{
	if (GameState)
	{
		GameState->OnScoreUpdated.RemoveDynamic(this, &UScoreboardWidget::UpdateScoreDisplay);
	}
	Super::NativeDestruct();
}

void UScoreboardWidget::UpdateScoreDisplay()
{
	if (!GameState) return;

	if (ScoreText)
	{
		ScoreText->SetText(FText::FromString(GameState->GetScoreString()));
	}

	if (OversText)
	{
		OversText->SetText(FText::FromString(FString::Printf(TEXT("Overs: %s"), *GameState->GetOversString())));
	}

	if (RunRateText)
	{
		RunRateText->SetText(FText::FromString(FString::Printf(TEXT("RR: %.2f"), GameState->CurrentRunRate)));
	}

	if (TargetText)
	{
		if (GameState->CurrentInningsNumber == 2)
		{
			TargetText->SetText(FText::FromString(FString::Printf(TEXT("Target: %d  Req RR: %.2f"),
				GameState->TargetScore, GameState->RequiredRunRate)));
			TargetText->SetVisibility(ESlateVisibility::Visible);
		}
		else
		{
			TargetText->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	if (LastBallText)
	{
		LastBallText->SetText(FText::FromString(GameState->LastBallResult));
	}
}
