// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCombatNotify.h"

#include "Enemy_CPP.h"

void UEnemyCombatNotify::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                     float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	AEnemy_CPP* enemy = Cast<AEnemy_CPP>(MeshComp->GetOwner());
	
	if (IsValid(enemy))
	{
		enemy->AttackColliderLeft();
		enemy->AttackColliderRight();
	}
}

void UEnemyCombatNotify::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	AEnemy_CPP* enemy = Cast<AEnemy_CPP>(MeshComp->GetOwner());
	
	if (IsValid(enemy))
	{
		enemy->DesactivateCollider();
	}
}

void UEnemyCombatNotify::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
}
