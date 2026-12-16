// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AudioManager_CPP.h"
#include "GameFramework/Actor.h"
#include "Cura_CPP.generated.h"

UCLASS()
class PLATAFORMAS25D_API ACura_CPP : public AActor
{
	GENERATED_BODY()
	
public:
	// Sets default values for this actor's properties
	ACura_CPP();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
public:
	UPROPERTY(EditAnywhere, Category = Stats)
	float cura = 10;
	
	UPROPERTY(EditAnywhere, Category = Object)
	USceneComponent* root;
	UPROPERTY(EditAnywhere, Category = Object)
	UStaticMeshComponent* medkit;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* curaSFX;
	
	UAudioManager_CPP* audioManager;
	
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
