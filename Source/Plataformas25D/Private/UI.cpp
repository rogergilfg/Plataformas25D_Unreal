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

void UUI::UpdateHeavyBar(float _percent)
{
	if (IsValid(HeavyBar))
	{
		HeavyBar->SetPercent(_percent);
	}
}
