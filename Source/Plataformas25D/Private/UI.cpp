// Fill out your copyright notice in the Description page of Project Settings.


#include "UI.h"

#include "MyGameInstance.h"

void UUI::UpdateLife()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	
	if (!IsValid(gameInstance))
	{
		return;
	}
	
	float percent = gameInstance->life/gameInstance->maxLife;
	
	LifeBar->SetPercent(percent);
	
	GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, "Gameplay valid");
}

void UUI::UpdateCollectionableText()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	
	if (!IsValid(gameInstance))
	{
		return;
	}
	
	CollectionableText->SetText(FText::AsNumber(gameInstance->collectionable));
}
