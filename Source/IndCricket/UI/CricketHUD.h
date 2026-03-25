// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "CricketHUD.generated.h"

class UUserWidget;

/**
 * CricketHUD — Manages all visible widgets.
 */
UCLASS()
class INDCRICKET_API ACricketHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UUserWidget> ScoreboardWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UUserWidget> PauseMenuWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UUserWidget> ResultWidgetClass;

	// Visible widgets
	UPROPERTY()
	UUserWidget* ScoreboardWidget;

	UPROPERTY()
	UUserWidget* PauseMenuWidget;

	UPROPERTY()
	UUserWidget* ResultWidget;

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void ShowScoreboard();

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void TogglePauseMenu();

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void ShowResultScreen();
};
