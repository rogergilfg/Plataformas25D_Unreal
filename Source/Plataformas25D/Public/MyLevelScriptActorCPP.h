// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Engine/LevelScriptActor.h"
#include "MyLevelScriptActorCPP.generated.h"

class USoundBase;

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API AMyLevelScriptActorCPP : public ALevelScriptActor
{
	GENERATED_BODY()
	
	public:
	UBoxComponent* winTrigger;
	
	UPROPERTY(EditAnywhere, Category = Level)
	FName nextLevel = "Escena2";
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* musicSFX;
	
	bool levelCompleted;
	
	virtual void BeginPlay() override;
	
	// void Tick( float DeltaSeconds ) override;
	
	UFUNCTION()
	void Win(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
