// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy_CPP.h"

#include "AIController.h"
#include "INodeAndChannelMappings.h"
#include "MainCharacterCPP.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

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
	audioManager = GetGameInstance()->GetSubsystem<UAudioManager_CPP>();
	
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
	if (IsValid(player))
	{
		if (PlayerDetected && !death && !IsPunching && !player->death)
		{
			AAIController* aiController = Cast<AAIController>(GetController());
			if (!IsValid(aiController))
			{
				return;
			}
			aiController->MoveToActor(player, stopDistance, false);
		}
	}
}

// Called to bind functionality to input
void AEnemy_CPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
}

void AEnemy_CPP::OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* _player = Cast<AMainCharacterCPP>(OtherActor);
	
	if (IsValid(_player) && death == false && PlayerHit == false
		&& OtherComponent == _player->GetCapsuleComponent())
	{
		PlayerHit = true;
		_player->TakeDamage(damage);
	}
}

void AEnemy_CPP::OnWatchPawn(APawn* Pawn)
{
	player = Cast<AMainCharacterCPP>(Pawn);
	
	if (IsValid(player))
	{
		PlayerDetected = true;
	}
}

void AEnemy_CPP::OnTouchPawn(FAIRequestID aiID, EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		Attack();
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
	
	if (IsValid(audioManager))
	{
		audioManager->PlaySound(hitSFX, GetActorLocation());
	}
	
	if (life <= 0)
	{
		death = true;
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetCharacterMovement()->DisableMovement();
		DesactivateCollider();
		PlayAnimMontage(deathMontage);
		
		if (IsValid(deathMontage))
		{
			GetWorld()->GetTimerManager().SetTimer(DeathTimer, this, &AEnemy_CPP::FinishDeath,
				deathMontage->GetPlayLength() - deathMontage->BlendOut.GetBlendTime());
		}
	}
	else
	{
			if (_combo >= 3)
			{
			
			}
			else
			{
				PlayAnimMontage(hit);
			
				OnHit = false;
			}
	}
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
	
	PlayerHit = false;
}

void AEnemy_CPP::FinishDeath()
{
	GetMesh()->bPauseAnims = true;
}


