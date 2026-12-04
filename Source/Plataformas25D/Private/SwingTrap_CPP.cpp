// Fill out your copyright notice in the Description page of Project Settings.


#include "SwingTrap_CPP.h"

#include "Enemy_CPP.h"

// Sets default values
ASwingTrap_CPP::ASwingTrap_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	timeLine = CreateDefaultSubobject<UTimelineComponent>("Timeline");
	spikeBall = CreateDefaultSubobject<UStaticMeshComponent>("SpikeDamage");
	palo = CreateDefaultSubobject<UStaticMeshComponent>("Palo");
	
	palo->SetupAttachment(RootComponent);
	spikeBall->SetupAttachment(palo);
}

// Called when the game starts or when spawned
void ASwingTrap_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	if (timelineCurve)
	{
		FOnTimelineFloat progressTimeline;
		progressTimeline.BindUFunction(this, "TimelineProgress");
		timeLine->AddInterpFloat(timelineCurve, progressTimeline);
		
		timeLine->SetLooping(true);
		timeLine->SetPlayRate(1.0f);
		timeLine->PlayFromStart();
	}
	
	if (spikeBall)
	{
		spikeBall->OnComponentBeginOverlap.AddDynamic(this, &ASwingTrap_CPP::OnBeginOverlap);
	}
}

// Called every frame
void ASwingTrap_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ASwingTrap_CPP::Trap()
{
	
}

void ASwingTrap_CPP::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                    UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* _player = Cast<AMainCharacterCPP>(OtherActor);
	if (_player)
	{
		_player->TakeDamage(trapDamage);
	}
}

void ASwingTrap_CPP::TimelineProgress(float Progress)
{
	SetActorRotation(FRotator(0.0f, 0.0f, Progress));
}

