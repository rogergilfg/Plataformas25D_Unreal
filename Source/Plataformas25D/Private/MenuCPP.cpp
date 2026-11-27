// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuCPP.h"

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
	UGameplayStatics::OpenLevel(this, "Escena1");
}

void UMenuCPP::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
