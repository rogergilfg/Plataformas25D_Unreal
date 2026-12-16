// Fill out your copyright notice in the Description page of Project Settings.


#include "WinCPP.h"

#include "MyGameInstance.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UWinCPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (IsValid(RestartButton) && IsValid(ExitButton))
	{
		RestartButton->OnClicked.AddDynamic(this, &UWinCPP::RestartButtonClicked);
		ExitButton->OnClicked.AddDynamic(this, &UWinCPP::ExitButtonClicked);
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

void UWinCPP::RestartButtonClicked()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		gameInstance->life = gameInstance->maxLife;
		gameInstance->collectionable = 0;
	}
	
	APlayerController* playerController = GetOwningPlayer();
	if (IsValid(playerController))
	{
		playerController->SetInputMode(FInputModeGameOnly());
		playerController->bShowMouseCursor = false;
	}
	UGameplayStatics::SetGamePaused(this, false);
	
	UGameplayStatics::OpenLevel(this, "Escena1");
}

void UWinCPP::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
