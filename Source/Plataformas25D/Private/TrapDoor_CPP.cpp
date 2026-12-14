// Fill out your copyright notice in the Description page of Project Settings.


#include "TrapDoor_CPP.h"

#include "MainCharacterCPP.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ATrapDoor_CPP::ATrapDoor_CPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	timeLine = CreateDefaultSubobject<UTimelineComponent>("Timeline");
	root = CreateDefaultSubobject<USceneComponent>("Root");
	trapDoor = CreateDefaultSubobject<UStaticMeshComponent>("TrapDoor");
	doorCollider = CreateDefaultSubobject<UBoxComponent>("DoorCollider");
	
	//El root no se mueve, solo gira la malla. Asi el collider se queda quieto
	RootComponent = root;
	trapDoor->SetupAttachment(RootComponent);
	doorCollider->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ATrapDoor_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	if (timelineCurve)
	{
		FOnTimelineFloat progressTimeline;
		progressTimeline.BindUFunction(this, "TimelineProgress");
		timeLine->AddInterpFloat(timelineCurve, progressTimeline);
		
		//Sin loop, solo baja y sube una vez cada vez que se pisa
		timeLine->SetLooping(false);
		timeLine->SetPlayRate(1.0f);
	}
	
	if (IsValid(doorCollider))
	{
		doorCollider->OnComponentBeginOverlap.AddDynamic(this, &ATrapDoor_CPP::OnBeginOverlap);
	}
}

// Called every frame
void ATrapDoor_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATrapDoor_CPP::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* _player = Cast<AMainCharacterCPP>(OtherActor);
	
	//Si ya se esta moviendo no se vuelve a activar
	if (IsValid(_player) && timeLine->IsPlaying() == false)
	{
		timeLine->PlayFromStart();
	}
}

void ATrapDoor_CPP::TimelineProgress(float Progress)
{
	trapDoor->SetRelativeRotation(FRotator(0.0f, 0.0f, Progress));
}
