// Fill out your copyright notice in the Description page of Project Settings.


#include "Boss_CPP.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ABoss_CPP::ABoss_CPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>("pawnSensing");
	punchRightCollider = CreateDefaultSubobject<USphereComponent>("punchRightCollider");
	escobaCintura = CreateDefaultSubobject<UStaticMeshComponent>("escobaCintura");
	escobaMano = CreateDefaultSubobject<UStaticMeshComponent>("escobaMano");
	escobaCollider = CreateDefaultSubobject<USphereComponent>("escobaCollider");
	
	//Los valores son los mismos que tenia el BossBlueprint
	pawnSensing->SightRadius = 5000;
	pawnSensing->SetPeripheralVisionAngle(78);
	GetCharacterMovement()->MaxWalkSpeed = 800;
	GetCapsuleComponent()->SetCapsuleRadius(40);
	
	GetMesh()->SetRelativeLocation(FVector(0, 0, -88));
	GetMesh()->SetRelativeRotation(FRotator(0, -90, 0));
	GetMesh()->SetRelativeScale3D(FVector(1.5f));
	
	//Mano derecha
	punchRightCollider->SetupAttachment(GetMesh(), "RightHand");
	punchRightCollider->SetRelativeLocation(FVector(0, -13, 2));
	punchRightCollider->SetSphereRadius(20);
	
	//Escoba guardada en la cintura, se ve desde el principio
	escobaCintura->SetupAttachment(GetMesh(), "Spine");
	escobaCintura->SetRelativeLocation(FVector(26.6f, 15.1f, -21.2f));
	escobaCintura->SetRelativeRotation(FRotator(31.2f, 63.4f, 5.8f));
	escobaCintura->SetRelativeScale3D(FVector(0.16f));
	escobaCintura->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	//Escoba en la mano, escondida hasta la segunda fase
	escobaMano->SetupAttachment(GetMesh(), "RightHand");
	escobaMano->SetRelativeLocation(FVector(14.9f, -17.5f, -1.6f));
	escobaMano->SetRelativeRotation(FRotator(31.2f, 63.4f, 65.8f));
	escobaMano->SetRelativeScale3D(FVector(0.16f));
	escobaMano->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	escobaMano->SetVisibility(false);
	
	escobaCollider->SetupAttachment(escobaMano);
	escobaCollider->SetRelativeLocation(FVector(7, 1, -249));
	escobaCollider->SetSphereRadius(175);
}

// Called when the game starts or when spawned
void ABoss_CPP::BeginPlay()
{
	Super::BeginPlay();
	
	maxLife = life;
	audioManager = GetGameInstance()->GetSubsystem<UAudioManager_CPP>();
	
	pawnSensing->OnSeePawn.AddDynamic(this, &ABoss_CPP::OnWatchPawn);
	punchRightCollider->OnComponentBeginOverlap.AddDynamic(this, &ABoss_CPP::OnPunchBeginOverlap);
	escobaCollider->OnComponentBeginOverlap.AddDynamic(this, &ABoss_CPP::OnEscobaBeginOverlap);
	
	DesactivateColliders();
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (!IsValid(aiController))
	{
		return;
	}
	aiController->ReceiveMoveCompleted.AddDynamic(this, &ABoss_CPP::OnTouchPawn);
}

// Called every frame
void ABoss_CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsValid(player))
	{
		if (PlayerDetected && !death && !IsPunching && !OnTransition && !player->death)
		{
			AAIController* aiController = Cast<AAIController>(GetController());
			if (!IsValid(aiController))
			{
				return;
			}
			//El false es el Stop On Overlap, para que se acerque lo suficiente y el golpe llegue
			aiController->MoveToActor(player, 110, false);
		}
	}
}

void ABoss_CPP::OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* _player = Cast<AMainCharacterCPP>(OtherActor);
	if (IsValid(_player) && death == false)
	{
		_player->TakeDamage(damage);
	}
}

void ABoss_CPP::OnEscobaBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMainCharacterCPP* _player = Cast<AMainCharacterCPP>(OtherActor);
	if (IsValid(_player) && death == false)
	{
		_player->TakeDamage(bossDamage);
	}
}

void ABoss_CPP::OnWatchPawn(APawn* Pawn)
{
	AMainCharacterCPP* _player = Cast<AMainCharacterCPP>(Pawn);
	if (IsValid(_player))
	{
		player = _player;
		PlayerDetected = true;
	}
}

void ABoss_CPP::OnTouchPawn(FAIRequestID aiID, EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		Attack();
	}
}

void ABoss_CPP::Attack()
{
	if (OnHit == false && death == false && IsPunching == false && OnTransition == false)
	{
		IsPunching = true;
		
		//En la segunda fase ataca con la escoba
		UAnimMontage* animMontage = punching;
		if (ModeBoss == true)
		{
			animMontage = punchingEscoba;
		}
		
		//PlayAnimMontage devuelve lo que dura la animacion
		float duration = PlayAnimMontage(animMontage);
		GetWorld()->GetTimerManager().SetTimer(PunchTimer, this, &ABoss_CPP::FinishAttack, duration + 0.1f);
	}
}

void ABoss_CPP::FinishAttack()
{
	IsPunching = false;
}

void ABoss_CPP::TakeDamage(float _damage)
{
	//Mientras saca la escoba no se le puede pegar
	if (death == true || OnTransition == true)
	{
		return;
	}
	
	OnHit = true;
	life = life - _damage;
	
	//El golpe corta su ataque, asi que se apagan sus colliders
	DesactivateColliders();
	
	if (life <= 0)
	{
		Die();
	}
	else if (life <= lifeModeBoss && ModeBoss == false)
	{
		StartTransition();
	}
	else
	{
		float duration = PlayAnimMontage(hit);
		
		if (IsValid(audioManager))
		{
			audioManager->PlaySound(hitSFX, GetActorLocation());
		}
		
		//Si ya estaba contando no se reinicia, para que no se quede bloqueado si le pegan seguido
		if (!GetWorld()->GetTimerManager().IsTimerActive(HitTimer))
		{
			GetWorld()->GetTimerManager().SetTimer(HitTimer, this, &ABoss_CPP::FinishHit, duration + 0.1f);
		}
	}
}

void ABoss_CPP::FinishHit()
{
	OnHit = false;
}

void ABoss_CPP::StartTransition()
{
	ModeBoss = true;
	OnTransition = true;
	
	//Se queda quieto mientras saca la escoba
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		aiController->StopMovement();
	}
	
	float duration = PlayAnimMontage(sacarEscoba);
	GetWorld()->GetTimerManager().SetTimer(TransitionTimer, this, &ABoss_CPP::FinishTransition, duration + 0.1f);
}

void ABoss_CPP::FinishTransition()
{
	//Empieza la segunda fase con toda la vida
	life = maxLife;
	OnTransition = false;
	OnHit = false;
}

void ABoss_CPP::Die()
{
	//La animacion de muerte la pone el Animation Blueprint con la variable death
	death = true;
	StopAnimMontage();
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		aiController->StopMovement();
	}
	
	//Pantalla de victoria
	APlayerController* playerController = GetWorld()->GetFirstPlayerController();
	if (IsValid(playerController) && IsValid(winClass))
	{
		UUserWidget* winUI = CreateWidget<UUserWidget>(playerController, winClass);
		winUI->AddToViewport();
		playerController->bShowMouseCursor = true;
	}
}

void ABoss_CPP::AttackColliderRight()
{
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ABoss_CPP::AttackColliderEscoba()
{
	escobaCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ABoss_CPP::DesactivateColliders()
{
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	escobaCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ABoss_CPP::CambiarEscoba()
{
	escobaCintura->SetVisibility(false);
	escobaMano->SetVisibility(true);
}
