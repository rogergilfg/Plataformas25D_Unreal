// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "FootstepNotify.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UFootstepNotify : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* stepSFX;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	float volume = 1;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	float hearDistance = 1500;
	
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;
};
