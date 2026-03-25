// Copyright IndCricket. All Rights Reserved.

#include "CricketSessionManager.h"
#include "OnlineSubsystem.h"
#include "OnlineSessionSettings.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Kismet/GameplayStatics.h"

ACricketSessionManager::ACricketSessionManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ACricketSessionManager::BeginPlay()
{
	Super::BeginPlay();

	IOnlineSubsystem* Subsystem = IOnlineSubsystem::Get();
	if (Subsystem)
	{
		SessionInterface = Subsystem->GetSessionInterface();
	}
}

void ACricketSessionManager::CreateSession(FName SessionName, int32 MaxPlayers, bool bIsLAN)
{
	if (!SessionInterface.IsValid()) return;

	FOnlineSessionSettings SessionSettings;
	SessionSettings.bIsLANMatch = bIsLAN;
	SessionSettings.NumPublicConnections = MaxPlayers;
	SessionSettings.bAllowJoinInProgress = true;
	SessionSettings.bAllowJoinViaPresence = true;
	SessionSettings.bShouldAdvertise = true;
	SessionSettings.bUsesPresence = true;
	SessionSettings.bUseLobbiesIfAvailable = true;

	SessionInterface->OnCreateSessionCompleteDelegates.AddUObject(this, &ACricketSessionManager::OnCreateSessionComplete);
	SessionInterface->CreateSession(0, SessionName, SessionSettings);
}

void ACricketSessionManager::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnSessionCreatedEvent.Broadcast(bWasSuccessful);

	if (bWasSuccessful)
	{
		// Travel to pitch level
		GetWorld()->ServerTravel("/Game/Maps/MainPitch?listen");
	}
}

void ACricketSessionManager::FindAndJoinSession()
{
	if (!SessionInterface.IsValid()) return;

	SessionSearch = MakeShareable(new FOnlineSessionSearch());
	SessionSearch->MaxSearchResults = 10000;
	SessionSearch->bIsLanQuery = false;
	SessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);

	SessionInterface->OnFindSessionsCompleteDelegates.AddUObject(this, &ACricketSessionManager::OnFindSessionsComplete);
	SessionInterface->FindSessions(0, SessionSearch.ToSharedRef());
}

void ACricketSessionManager::OnFindSessionsComplete(bool bWasSuccessful)
{
	if (bWasSuccessful && SessionSearch->SearchResults.Num() > 0)
	{
		// Join the first found session
		const FOnlineSessionSearchResult& SearchResult = SessionSearch->SearchResults[0];

		SessionInterface->OnJoinSessionCompleteDelegates.AddUObject(this, &ACricketSessionManager::OnJoinSessionComplete);
		SessionInterface->JoinSession(0, NAME_GameSession, SearchResult);
	}
	else
	{
		OnSessionJoinedEvent.Broadcast(false);
	}
}

void ACricketSessionManager::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	bool bSuccess = (Result == EOnJoinSessionCompleteResult::Success);

	if (bSuccess)
	{
		FString ConnectInfo;
		if (SessionInterface->GetResolvedConnectString(SessionName, ConnectInfo))
		{
			APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
			if (PC)
			{
				PC->ClientTravel(ConnectInfo, ETravelType::TRAVEL_Absolute);
			}
		}
	}

	OnSessionJoinedEvent.Broadcast(bSuccess);
}
