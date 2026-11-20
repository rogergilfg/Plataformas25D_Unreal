// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainCharacterCPP.h"
#include "Animation/AnimInstance.h"
#include "MyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UMyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
	public:
		AMainCharacterCPP* player;
	
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		float horizontal;
	
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		bool jumping;
	
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		bool isFalling;
	
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		bool isClimbing;
	
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
		bool death;
	
	
	
		virtual void NativeUpdateAnimation(float DeltaSeconds) override; //Es como un update del blueprint en el Anim
	
		virtual void NativeInitializeAnimation() override; // Es como un start del blueprint en el Anim
};
