// Copyright IndCricket. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "CricketSessionManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionCreated, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionJoined, bool, bWasSuccessful);

/**
 * CricketSessionManager — Handles EOS/Online Subsystem matchmaking.
 */
UCLASS()
class INDCRICKET_API ACricketSessionManager : public AActor
{
	GENERATED_BODY()

public:
	ACricketSessionManager();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	void CreateSession(FName SessionName, int32 MaxPlayers, bool bIsLAN);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	void FindAndJoinSession();

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnSessionCreated OnSessionCreatedEvent;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnSessionJoined OnSessionJoinedEvent;

protected:
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnFindSessionsComplete(bool bWasSuccessful);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);

private:
	IOnlineSessionPtr SessionInterface;
	TSharedPtr<class FOnlineSessionSearch> SessionSearch;
};
