// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase_CPP.h"

AMyGameModeBase_CPP::AMyGameModeBase_CPP()
{
	//Aqui creamos nuestro propio GameMode
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawn 
	(TEXT("/Game/BlueprintsCPP/MyCharacterBP"));
	if (PlayerPawn.Class != NULL)
	{
		DefaultPawnClass = PlayerPawn.Class;
	}
}
