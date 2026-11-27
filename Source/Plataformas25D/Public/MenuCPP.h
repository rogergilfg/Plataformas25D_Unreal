// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MenuCPP.generated.h"

class UButton;
/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UMenuCPP : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	
	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta=(BindWidget))
	UButton* PlayButton;
	
	UPROPERTY(meta=(BindWidget))
	UButton* ExitButton;
	
	UFUNCTION()
	void PlayButtonClicked();
	UFUNCTION()
	void ExitButtonClicked();
	
};
