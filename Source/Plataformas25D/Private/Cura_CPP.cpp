// Fill out your copyright notice in the Description page of Project Settings.


#include "Cura_CPP.h"

#include "MainCharacterCPP.h"

// Sets default values
ACura_CPP::ACura_CPP()
{
	PrimaryActorTick.bCanEverTick = false;
	
	root = CreateDefaultSubobject<USceneComponent>("Root");
	medkit = CreateDefaultSubobject<UStaticMeshComponent>("Medkit");
	
	RootComponent = root;
	medkit->SetupAttachment(root);
	
	medkit->SetRelativeScale3D(FVector(0.02f));
	medkit->SetCollisionProfileName("OverlapAllDynamic");
}

// Called when the game starts or when spawned
void ACura_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	audioManager = GetGameInstance()->GetSubsystem<UAudioManager_CPP>();
	
	if (IsValid(medkit))
	{
		medkit->OnComponentBeginOverlap.AddDynamic(this, &ACura_CPP::OnBeginOverlap);
	}
}

void ACura_CPP::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* player = Cast<AMainCharacterCPP>(OtherActor);
	if (IsValid(player))
	{
		player->GetHealth(cura);
		
		if (IsValid(audioManager))
		{
			audioManager->PlaySound(curaSFX, GetActorLocation());
		}
		
		Destroy();
	}
}
