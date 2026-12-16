// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuCPP.h"

#include "MyGameInstance.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UMenuCPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	PlayButton->OnClicked.AddDynamic(this, &UMenuCPP::PlayButtonClicked);
	ExitButton->OnClicked.AddDynamic(this, &UMenuCPP::ExitButtonClicked);
	
}

void UMenuCPP::PlayButtonClicked()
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
	
	UGameplayStatics::OpenLevel(this, "Escena1");
}

void UMenuCPP::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
