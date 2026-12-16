// Fill out your copyright notice in the Description page of Project Settings.


#include "DeathCPP.h"

#include "MainCharacterCPP.h"
#include "MyGameInstance.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UDeathCPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (IsValid(RestartButton) && IsValid(ExitButton))
	{
		RestartButton->OnClicked.AddDynamic(this, &UDeathCPP::RestartButtonClicked);
		ExitButton->OnClicked.AddDynamic(this, &UDeathCPP::ExitButtonClicked);
	}
	
	UGameplayStatics::SetGamePaused(this, true);
	
	APlayerController* playerController = GetOwningPlayer();
	if (IsValid(playerController))
	{
		FInputModeUIOnly inputMode;
		inputMode.SetWidgetToFocus(TakeWidget());
		playerController->SetInputMode(inputMode);
		playerController->bShowMouseCursor = true;
	}
}

void UDeathCPP::RestartButtonClicked()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	AMainCharacterCPP* player = Cast<AMainCharacterCPP>(GetOwningPlayerPawn());
	if (IsValid(gameInstance))
	{
		gameInstance->life = gameInstance->maxLife;
		
		if (IsValid(player))
		{
			gameInstance->collectionable = player->collectionableStart;
		}
	}
	
	Unpause();
	UGameplayStatics::OpenLevel(this, FName(UGameplayStatics::GetCurrentLevelName(this)));
}

void UDeathCPP::ExitButtonClicked()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		gameInstance->life = gameInstance->maxLife;
		gameInstance->collectionable = 0;
	}
	
	Unpause();
	UGameplayStatics::OpenLevel(this, "MainMenu");
}

void UDeathCPP::Unpause()
{
	APlayerController* playerController = GetOwningPlayer();
	if (IsValid(playerController))
	{
		playerController->SetInputMode(FInputModeGameOnly());
		playerController->bShowMouseCursor = false;
	}
	UGameplayStatics::SetGamePaused(this, false);
}
