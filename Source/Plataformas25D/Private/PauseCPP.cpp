// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseCPP.h"

#include "MainCharacterCPP.h"
#include "MyGameInstance.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UPauseCPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (IsValid(ContinueButton) && IsValid(ExitButton))
	{
		ContinueButton->OnClicked.AddDynamic(this, &UPauseCPP::ContinueButtonClicked);
		ExitButton->OnClicked.AddDynamic(this, &UPauseCPP::ExitButtonClicked);
	}
	
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(gameInstance) && IsValid(CollectionableText))
	{
		CollectionableText->SetText(FText::AsNumber(gameInstance->collectionable));
	}
}

void UPauseCPP::ContinueButtonClicked()
{
	AMainCharacterCPP* player = Cast<AMainCharacterCPP>(GetOwningPlayerPawn());
	if (IsValid(player))
	{
		player->ResumeGame();
	}
}

void UPauseCPP::ExitButtonClicked()
{
	APlayerController* playerController = GetOwningPlayer();
	if (IsValid(playerController))
	{
		playerController->SetInputMode(FInputModeGameOnly());
	}
	UGameplayStatics::SetGamePaused(this, false);
	
	UGameplayStatics::OpenLevel(this, "MainMenu");
}
