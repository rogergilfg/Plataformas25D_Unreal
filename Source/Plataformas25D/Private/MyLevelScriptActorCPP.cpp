// Fill out your copyright notice in the Description page of Project Settings.


#include "MyLevelScriptActorCPP.h"

#include "EngineUtils.h"
#include "MainCharacterCPP.h"
#include "Kismet/GameplayStatics.h"

void AMyLevelScriptActorCPP::BeginPlay()
{
	Super::BeginPlay();
	
	for (TActorIterator<AActor> actors(GetWorld()); actors; ++actors)
	{
		if (actors->ActorHasTag("Win"))
		{
			winTrigger = actors->FindComponentByClass<UBoxComponent>();
		}
	}
	
	if (!IsValid(winTrigger))
	{
		return;
	}
	
	winTrigger->OnComponentBeginOverlap.AddDynamic(this, &AMyLevelScriptActorCPP::Win);
}

void AMyLevelScriptActorCPP::Win(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//El player ha llegado a la meta y ha superado el nivel
	AMainCharacterCPP* player = Cast<AMainCharacterCPP>(OtherActor);
	
	if (!IsValid(player) || levelCompleted == true)
	{
		return;
	}
	
	levelCompleted = true;
	UGameplayStatics::OpenLevel(this, nextLevel);
}


