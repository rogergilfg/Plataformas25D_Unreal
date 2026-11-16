// Fill out your copyright notice in the Description page of Project Settings.


#include "MyAnimInstance.h"

void UMyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (IsValid(player))
	{
		horizontal = FMath::Abs(player->horizontal);
		jumping = player->jumping;
	}
}

void UMyAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	player=Cast<AMainCharacterCPP>(TryGetPawnOwner());
}
