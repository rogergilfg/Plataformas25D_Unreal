// Fill out your copyright notice in the Description page of Project Settings.


#include "Collectionable_CPP.h"

#include "MainCharacterCPP.h"

// Sets default values
ACollectionable_CPP::ACollectionable_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	tennisBall = CreateDefaultSubobject<USphereComponent>("TennisBallCollider");
	
}

// Called when the game starts or when spawned
void ACollectionable_CPP::BeginPlay()
{
	Super::BeginPlay();
	audioManager = GetGameInstance()->GetSubsystem<UAudioManager_CPP>();
	
	if (IsValid(tennisBall))
	{
		tennisBall->OnComponentBeginOverlap.AddDynamic(this, &ACollectionable_CPP::OnBeginOverlap);
	}
}

// Called every frame
void ACollectionable_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACollectionable_CPP::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* player = Cast<AMainCharacterCPP>(OtherActor);
	if (IsValid(player))
	{
		player->GetCollectionables(this);
		
		if (IsValid(audioManager))
		{
			audioManager->PlaySound(collectSFX, GetActorLocation());
		}
		
		Destroy();
	}
}

