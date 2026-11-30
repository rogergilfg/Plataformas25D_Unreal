// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy_CPP.h"

#include "AIController.h"
#include "INodeAndChannelMappings.h"
#include "MainCharacterCPP.h"

// Sets default values
AEnemy_CPP::AEnemy_CPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>("pawnSensing");
	punchLeftCollider = CreateDefaultSubobject<USphereComponent>("punchLeftCollider");
	punchRightCollider = CreateDefaultSubobject<USphereComponent>("punchRightCollider");
	
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules
		(EAttachmentRule::SnapToTarget,
		EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld,
		false);
	
	punchRightCollider->AttachToComponent(GetMesh(), attachmentRules , "RightHand");
	punchRightCollider->SetSphereRadius(18);
	
	punchLeftCollider->AttachToComponent(GetMesh(), attachmentRules , "LeftHand");
	punchLeftCollider->SetSphereRadius(18);
	
}

// Called when the game starts or when spawned
void AEnemy_CPP::BeginPlay()
{
	Super::BeginPlay();
	pawnSensing->OnSeePawn.AddDynamic(this, &AEnemy_CPP::OnWatchPawn);
	
	if (IsValid(punchLeftCollider) && IsValid(punchRightCollider))
	{
		punchLeftCollider->OnComponentBeginOverlap.AddDynamic(this, &AEnemy_CPP::OnPunchBeginOverlap);
		punchRightCollider->OnComponentBeginOverlap.AddDynamic(this, &AEnemy_CPP::OnPunchBeginOverlap);
	}
	
	DesactivateCollider();
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (!IsValid(aiController))
	{
		return;
	}
	aiController->ReceiveMoveCompleted.AddDynamic(this, &AEnemy_CPP::OnTouchPawn);
}
// Called every frame
void AEnemy_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemy_CPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (player->death == false && death == false && IsPunching == false && PlayerDetected == true)
	{
		AAIController* aiController = Cast<AAIController>(GetController());
		if (IsValid(aiController))
		{
			aiController->MoveToActor(player, 100);
		}
	}
}

void AEnemy_CPP::OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("OnPunchBeginOverlap"));
	player = Cast<AMainCharacterCPP>(OtherActor);
	if (IsValid(player) && death == false)
	{
		player->TakeDamage(damage);
	}
}

void AEnemy_CPP::OnWatchPawn(APawn* Pawn)
{
	player = Cast<AMainCharacterCPP>(Pawn);
	
	if (!IsValid(player))
	{
		return;
	}
	
	PlayerDetected = true;
}

void AEnemy_CPP::OnTouchPawn(FAIRequestID aiID, EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Success"));
		Attack();
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("No he llegado"));
	}
}

void AEnemy_CPP::Attack()
{
	if (OnHit == false && death == false && IsPunching == false && player->death == false)
	{
		IsPunching = true;
		PlayAnimMontage(punching);
		GetWorld()->GetTimerManager().SetTimer(PunchTimer, this, &AEnemy_CPP::FinishAttack, 
			punching->GetPlayLength());
	}
}

void AEnemy_CPP::FinishAttack()
{
	IsPunching = false;
}

void AEnemy_CPP::TakeDamage(float _damage, int _combo)
{
	if (death == true)
	{
		return;
	}
	
	OnHit = true;
	
	life = life - _damage;
	
	if (life <= 0)
	{
		death = true;
		PlayAnimMontage(deathMontage);
	}
	else
	{
			if (_combo >= 3)
			{
			
			}
			else
			{
				PlayAnimMontage(hit);
			
				if (IsValid(audioManager))
				{
					audioManager->PlaySound(hitSFX, GetActorLocation());
				}
			
				OnHit = false;
			}
	}
}

void AEnemy_CPP::FinishHit()
{
}

void AEnemy_CPP::AttackColliderLeft()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AEnemy_CPP::AttackColliderRight()
{
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AEnemy_CPP::DesactivateCollider()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

