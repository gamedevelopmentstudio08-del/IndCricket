// Copyright IndCricket. All Rights Reserved.

#include "CricketHUD.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void ACricketHUD::BeginPlay()
{
	Super::BeginPlay();
	ShowScoreboard();
}

void ACricketHUD::ShowScoreboard()
{
	if (ScoreboardWidgetClass && !ScoreboardWidget)
	{
		ScoreboardWidget = CreateWidget<UUserWidget>(GetWorld(), ScoreboardWidgetClass);
		if (ScoreboardWidget)
		{
			ScoreboardWidget->AddToViewport();
		}
	}
}

void ACricketHUD::TogglePauseMenu()
{
	if (!PauseMenuWidget && PauseMenuWidgetClass)
	{
		PauseMenuWidget = CreateWidget<UUserWidget>(GetWorld(), PauseMenuWidgetClass);
	}

	if (PauseMenuWidget)
	{
		if (PauseMenuWidget->IsInViewport())
		{
			PauseMenuWidget->RemoveFromParent();
			UGameplayStatics::SetGamePaused(GetWorld(), false);
		}
		else
		{
			PauseMenuWidget->AddToViewport(10);
			UGameplayStatics::SetGamePaused(GetWorld(), true);
		}
	}
}

void ACricketHUD::ShowResultScreen()
{
	if (ResultWidgetClass && !ResultWidget)
	{
		ResultWidget = CreateWidget<UUserWidget>(GetWorld(), ResultWidgetClass);
		if (ResultWidget)
		{
			ResultWidget->AddToViewport(20);
		}
	}
}
