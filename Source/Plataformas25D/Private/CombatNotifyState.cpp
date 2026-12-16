// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatNotifyState.h"

#include "MainCharacterCPP.h"

void UCombatNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                     float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	//Se ejecuta cuando empieza el NotifyState
	AMainCharacterCPP* myCharacter = Cast<AMainCharacterCPP>(MeshComp->GetOwner());
	if (IsValid(myCharacter))
	{
		myCharacter->PlayAttackSound();
		
		if (myCharacter->heavyAttacking == true)
		{
			myCharacter->FootCollider();
		}
		else
		{
			myCharacter->PunchCollider();
			myCharacter->FootCollider();
			myCharacter->KneeCollider();
		}
	}
}

void UCombatNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	//Se ejecuta cuando termina el NotifyState
	AMainCharacterCPP* myCharacter = Cast<AMainCharacterCPP>(MeshComp->GetOwner());
	if (IsValid(myCharacter))
	{
		myCharacter->DesactivateColliders();
	}
}

void UCombatNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	//Se ejecuta cada frame que el NotifyState esté activo
}
