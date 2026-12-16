// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/GameModeBase.h"
#include "MenuGameModeCPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API AMenuGameModeCPP : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AMenuGameModeCPP();
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* musicSFX;
	
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUserWidget> menuClass;
	
protected:
	virtual void BeginPlay() override;
};
