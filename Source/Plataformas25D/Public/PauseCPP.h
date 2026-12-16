// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseCPP.generated.h"

class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UPauseCPP : public UUserWidget
{
	GENERATED_BODY()
	
protected:

	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(meta=(BindWidget))
	UButton* ContinueButton;
	
	UPROPERTY(meta=(BindWidget))
	UButton* ExitButton;
	
	UPROPERTY(meta=(BindWidget))
	UTextBlock* CollectionableText;
	
	UFUNCTION()
	void ContinueButtonClicked();
	UFUNCTION()
	void ExitButtonClicked();

};
