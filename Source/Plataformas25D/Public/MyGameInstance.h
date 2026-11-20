// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere, Category = "Parametros")
	float life;
	UPROPERTY(EditAnywhere, Category = "Parametros")
	float maxLife;
	UPROPERTY(EditAnywhere, Category = "Parametros")
	int collectable;
	
	//UFUNCTION(BlueprintCallable)
	//virtual void Init() override;
};
