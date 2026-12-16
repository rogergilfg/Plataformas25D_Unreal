// Fill out your copyright notice in the Description page of Project Settings.


#include "FootstepNotify.h"

#include "Kismet/GameplayStatics.h"

void UFootstepNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!IsValid(MeshComp) || stepSFX == nullptr)
	{
		return;
	}
	
	FVector location = MeshComp->GetComponentLocation();
	float stepVolume = volume;
	
	APawn* player = UGameplayStatics::GetPlayerPawn(MeshComp, 0);
	if (IsValid(player))
	{
		float distance = FVector::Dist(location, player->GetActorLocation());
		
		if (distance >= hearDistance)
		{
			return;
		}
		
		stepVolume = volume * (1 - distance / hearDistance);
	}
	
	UGameplayStatics::PlaySoundAtLocation(MeshComp, stepSFX, location, stepVolume);
}
