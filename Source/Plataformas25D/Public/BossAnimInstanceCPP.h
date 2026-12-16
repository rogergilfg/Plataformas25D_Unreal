// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Boss_CPP.h"
#include "Animation/AnimInstance.h"
#include "BossAnimInstanceCPP.generated.h"

/**
 *
 */
UCLASS()
class PLATAFORMAS25D_API UBossAnimInstanceCPP : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ABoss_CPP* boss;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float horizontalSpeed;
	
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
	virtual void NativeInitializeAnimation() override;
	
	UFUNCTION()
	void AnimNotify_AttackRight();
	UFUNCTION()
	void AnimNotify_AttackRightDes();
	UFUNCTION()
	void AnimNotify_ActivarBoss();
	UFUNCTION()
	void AnimNotify_ActivarDamage();
	UFUNCTION()
	void AnimNotify_DesactivarDamage();
};
