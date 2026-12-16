// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeathCPP.generated.h"

class UButton;
/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UDeathCPP : public UUserWidget
{
	GENERATED_BODY()
	
protected:

	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(meta=(BindWidget))
	UButton* RestartButton;
	
	UPROPERTY(meta=(BindWidget))
	UButton* ExitButton;
	
	UFUNCTION()
	void RestartButtonClicked();
	UFUNCTION()
	void ExitButtonClicked();
	
	void Unpause();
};
