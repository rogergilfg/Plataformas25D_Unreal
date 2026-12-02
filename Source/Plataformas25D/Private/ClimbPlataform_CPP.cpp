// Fill out your copyright notice in the Description page of Project Settings.


#include "ClimbPlataform_CPP.h"

// Sets default values
AClimbPlataform_CPP::AClimbPlataform_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	climbCollider = CreateDefaultSubobject<UBoxComponent>("ClimbCollider");
	
}

// Called when the game starts or when spawned
void AClimbPlataform_CPP::BeginPlay()
{
	Super::BeginPlay();
	if (IsValid(climbCollider))
	{
		climbCollider->OnComponentBeginOverlap.AddDynamic(this, &AClimbPlataform_CPP::ClimbBeginOverlap);
	}
}

// Called every frame
void AClimbPlataform_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AClimbPlataform_CPP::ClimbBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
}

