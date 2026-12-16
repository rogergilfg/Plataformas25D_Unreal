// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AudioManager_CPP.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "Collectionable_CPP.generated.h"

UCLASS()
class PLATAFORMAS25D_API ACollectionable_CPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACollectionable_CPP();

	USphereComponent* tennisBall;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* collectSFX;
	
	UAudioManager_CPP* audioManager;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor,UPrimitiveComponent* OtherComponent, 
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

};
