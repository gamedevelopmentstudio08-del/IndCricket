// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BowlerPawn.h"
#include "BowlingAIComponent.generated.h"

/** AI difficulty levels */
UENUM(BlueprintType)
enum class EAIDifficulty : uint8
{
	Easy		UMETA(DisplayName = "Easy"),
	Medium		UMETA(DisplayName = "Medium"),
	Hard		UMETA(DisplayName = "Hard"),
	Pro			UMETA(DisplayName = "Pro")
};

/**
 * BowlingAIComponent — Decides which delivery to bowl based on difficulty and match state.
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INDCRICKET_API UBowlingAIComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBowlingAIComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	EAIDifficulty DifficultyLevel = EAIDifficulty::Medium;

	UFUNCTION(BlueprintCallable, Category = "AI")
	EDeliveryType DecideNextDelivery();

protected:
	virtual void BeginPlay() override;

private:
	EDeliveryType GetRandomDelivery() const;
};
