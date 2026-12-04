// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "SwingTrap_CPP.generated.h"

UCLASS()
class PLATAFORMAS25D_API ASwingTrap_CPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASwingTrap_CPP();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	
	FTimerHandle timer;
	float trapDamage = 20;
	
	UPROPERTY()
	UTimelineComponent* timeLine;
	UPROPERTY(EditAnywhere, Category = Timeline)
	UCurveFloat* timelineCurve;
	UPROPERTY(EditAnywhere, Category = Object)
	UStaticMeshComponent* spikeBall;
	UPROPERTY(EditAnywhere, Category = Object)
	UStaticMeshComponent* palo;
	
	virtual void Tick(float DeltaTime) override;
	
	void Trap();
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
			AActor* OtherActor, UPrimitiveComponent* OtherComponent,
			int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void TimelineProgress(float Progress);
};
