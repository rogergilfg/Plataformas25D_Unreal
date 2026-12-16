// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AudioManager_CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMAS25D_API UAudioManager_CPP : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	UAudioComponent* musicSFX;
	
	void PlaySound(USoundBase* _sfx, FVector _location);
	void PlayMusic(USoundBase* _music);
	void StopSound();
};
