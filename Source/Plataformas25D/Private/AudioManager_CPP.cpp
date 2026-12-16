// Fill out your copyright notice in the Description page of Project Settings.


#include "AudioManager_CPP.h"

#include "AudioManager_CPP.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

void UAudioManager_CPP::PlaySound(USoundBase* _sfx, FVector _location)
{
	UGameplayStatics::PlaySoundAtLocation(this, _sfx, _location);
}

void UAudioManager_CPP::PlayMusic(USoundBase* _music)
{
	if (IsValid(musicSFX) && musicSFX->IsPlaying() && musicSFX->Sound == _music)
	{
		return;
	}
	
	StopSound();
	
	musicSFX = UGameplayStatics::SpawnSound2D(this, _music, 1, 1, 0, nullptr, true);
}

void UAudioManager_CPP::StopSound()
{
	if (musicSFX)
	{
		musicSFX->Stop();
	}
}