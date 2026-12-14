// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "TrapDoor_CPP.generated.h"

UCLASS()
class PLATAFORMAS25D_API ATrapDoor_CPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATrapDoor_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	UPROPERTY()
	UTimelineComponent* timeLine;
	
	UPROPERTY(EditAnywhere, Category = Timeline)
	UCurveFloat* timelineCurve;
	
	UPROPERTY(EditAnywhere, Category = Object)
	USceneComponent* root;
	
	UPROPERTY(EditAnywhere, Category = Object)
	UStaticMeshComponent* trapDoor;
	
	UPROPERTY(EditAnywhere, Category = Object)
	UBoxComponent* doorCollider;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void TimelineProgress(float Progress);
};
