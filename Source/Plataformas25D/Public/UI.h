// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "UI.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* LifeBar;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* CollectionableText;
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HeavyBar;
	
	void UpdateLife();
	void UpdateCollectionableText();
	void UpdateHeavyBar(float _percent);
};
