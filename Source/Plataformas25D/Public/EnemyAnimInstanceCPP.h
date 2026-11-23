// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy_CPP.h"
#include "Animation/AnimInstance.h"
#include "EnemyAnimInstanceCPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UEnemyAnimInstanceCPP : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	AEnemy_CPP* enemy;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float horizontalSpeed;
	
	
	
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; //Es como un update del blueprint en el Anim
	
	virtual void NativeInitializeAnimation() override; // Es como un start del blueprint en el Anim
};
