// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuGameModeCPP.h"

#include "AudioManager_CPP.h"

AMenuGameModeCPP::AMenuGameModeCPP()
{
	DefaultPawnClass = nullptr;
}

void AMenuGameModeCPP::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* playerController = GetWorld()->GetFirstPlayerController();
	if (IsValid(playerController) && IsValid(menuClass))
	{
		UUserWidget* menuUI = CreateWidget<UUserWidget>(playerController, menuClass);
		menuUI->AddToViewport();
		
		FInputModeUIOnly inputMode;
		inputMode.SetWidgetToFocus(menuUI->TakeWidget());
		playerController->SetInputMode(inputMode);
		playerController->bShowMouseCursor = true;
	}
	
	UAudioManager_CPP* audioManager = GetGameInstance()->GetSubsystem<UAudioManager_CPP>();
	if (IsValid(audioManager) && musicSFX != nullptr)
	{
		audioManager->PlayMusic(musicSFX);
	}
}
