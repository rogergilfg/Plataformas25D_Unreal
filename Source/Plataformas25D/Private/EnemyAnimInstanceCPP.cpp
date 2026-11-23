// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAnimInstanceCPP.h"

#include "GameFramework/CharacterMovementComponent.h"

void UEnemyAnimInstanceCPP::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (IsValid(enemy))
	{
		horizontalSpeed = FMath::Abs(enemy->GetCharacterMovement()->Velocity.X);
		death = enemy->death;
	}
}

void UEnemyAnimInstanceCPP::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	enemy=Cast<AEnemy_CPP>(TryGetPawnOwner());
}
