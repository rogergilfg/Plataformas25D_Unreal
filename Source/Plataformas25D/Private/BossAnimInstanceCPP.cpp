// Fill out your copyright notice in the Description page of Project Settings.


#include "BossAnimInstanceCPP.h"

#include "GameFramework/CharacterMovementComponent.h"

void UBossAnimInstanceCPP::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (IsValid(boss))
	{
		horizontalSpeed = FMath::Abs(boss->GetCharacterMovement()->Velocity.X);
		death = boss->death;
	}
}

void UBossAnimInstanceCPP::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	boss = Cast<ABoss_CPP>(TryGetPawnOwner());
}

void UBossAnimInstanceCPP::AnimNotify_AttackRight()
{
	if (IsValid(boss))
	{
		boss->AttackColliderRight();
	}
}

void UBossAnimInstanceCPP::AnimNotify_AttackRightDes()
{
	if (IsValid(boss))
	{
		boss->DesactivateColliders();
	}
}

void UBossAnimInstanceCPP::AnimNotify_ActivarBoss()
{
	if (IsValid(boss))
	{
		boss->CambiarEscoba();
	}
}

void UBossAnimInstanceCPP::AnimNotify_ActivarDamage()
{
	if (IsValid(boss))
	{
		boss->AttackColliderEscoba();
	}
}

void UBossAnimInstanceCPP::AnimNotify_DesactivarDamage()
{
	if (IsValid(boss))
	{
		boss->DesactivateColliders();
	}
}
