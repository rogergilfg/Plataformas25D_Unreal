// Fill out your copyright notice in the Description page of Project Settings.


#include "MainCharacterCPP.h"

#include <ThirdParty/ShaderConductor/ShaderConductor/External/DirectXShaderCompiler/include/dxc/DXIL/DxilConstants.h>

#include "AudioManager_CPP.h"
#include "Boss_CPP.h"
#include "ClimbPlataform_CPP.h"
#include "Enemy_CPP.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MyGameInstance.h"
#include "MyLevelScriptActorCPP.h"
#include "Components/AudioComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

class UEnhancedInputLocalPlayerSubsystem;
// Sets default values
AMainCharacterCPP::AMainCharacterCPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	camera = CreateDefaultSubobject<UCameraComponent>("MainCamera");
	camera->SetupAttachment(RootComponent);
	punchRightCollider = CreateDefaultSubobject<USphereComponent>("RightPunch");
	kickCollider = CreateDefaultSubobject<USphereComponent>("RightFoot");
	kneeCollider = CreateDefaultSubobject<USphereComponent>("RightUpLeg");
	
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules
		(EAttachmentRule::SnapToTarget,
		EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld,
		false);
	
	punchRightCollider->AttachToComponent(GetMesh(), attachmentRules , "RightHand");
	punchRightCollider->SetSphereRadius(18);
	
	kickCollider->AttachToComponent(GetMesh(), attachmentRules , "RightFoot");
	kickCollider->SetSphereRadius(18);
	
	kneeCollider->AttachToComponent(GetMesh(), attachmentRules , "RightUpLeg");
	kneeCollider->SetSphereRadius(18);
}

// Called when the game starts or when spawned
void AMainCharacterCPP::BeginPlay()
{
	Super::BeginPlay();
	
	DesactivateColliders();
	
	audioManager = GetGameInstance()->GetSubsystem<UAudioManager_CPP>();
	
	USoundBase* music = musicSFX;
	AMyLevelScriptActorCPP* levelScript = Cast<AMyLevelScriptActorCPP>(GetWorld()->GetLevelScriptActor());
	if (IsValid(levelScript) && levelScript->musicSFX != nullptr)
	{
		music = levelScript->musicSFX;
	}
	
	if (IsValid(audioManager) && music != nullptr)
	{
		audioManager->PlayMusic(music);
	}
	
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(gameInstance))
	{
		collectionableStart = gameInstance->collectionable;
	}
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	
	UEnhancedInputLocalPlayerSubsystem* subsystem = 
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer());
	if (!IsValid(subsystem))
	{
		return;
	}
	
	subsystem->AddMappingContext(mappingContext, 0);
	
	//UE_Log(LogTemp, Log), TEXT("Aura")); Imprimir en el Log de Unreal
	
	if (IsValid(punchRightCollider) && IsValid(kickCollider) && IsValid(kneeCollider))
	{
		punchRightCollider->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacterCPP::OnPunchBeginOverlap);
		kickCollider->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacterCPP::OnPunchBeginOverlap);
		kneeCollider->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacterCPP::OnPunchBeginOverlap);
	}
	
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacterCPP::OnClimbOverlapBegin);
	GetCapsuleComponent()->OnComponentEndOverlap.AddDynamic(this, &AMainCharacterCPP::OnClimbOverlapEnd);

	
	GameplayUI = CreateWidget<UUI>(playerController, UIClass);
	
	if (IsValid(GameplayUI))
	{
		GameplayUI->AddToViewport();
		GetWorld()->GetTimerManager().SetTimer(timerLife, GameplayUI, &UUI::UpdateLife, 0.1f);
		GetWorld()->GetTimerManager().SetTimer(timerCollectionables, GameplayUI, &UUI::UpdateCollectionableText, 0.1f);
		
		//GameplayUI->UpdateLife();
		//GameplayUI->UpdateCollectionableText();
	}
}

// Called every frame
void AMainCharacterCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsValid(GameplayUI))
	{
		float heavyPercent = 1;
		
		if (heavyReady == false)
		{
			heavyPercent = GetWorld()->GetTimerManager().GetTimerElapsed(heavyTimer) / heavyCooldown;
		}
		
		GameplayUI->UpdateHeavyBar(heavyPercent);
	}
	
	if (!GetCharacterMovement()->IsFalling() || GetVelocity().Z >= 0)
	{
		fallStartZ = GetActorLocation().Z;
	}
	else if (fallSoundPlayed == false && climbing == false && fallStartZ - GetActorLocation().Z > fallSoundHeight)
	{
		fallSoundPlayed = true;
		fallSound = UGameplayStatics::SpawnSoundAttached(fallSFX, GetRootComponent());
	}

}

// Called to bind functionality to input
void AMainCharacterCPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* enhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (!IsValid(enhancedInput))
	{
		return;
	}
	
	enhancedInput->BindAction(moveAction, ETriggerEvent::Triggered, this, &AMainCharacterCPP::Move);
	enhancedInput->BindAction(moveAction, ETriggerEvent::Completed, this, &AMainCharacterCPP::StopMovement);
	enhancedInput->BindAction(pauseAction, ETriggerEvent::Started, this, &AMainCharacterCPP::Pause);
	enhancedInput->BindAction(punchAction, ETriggerEvent::Started, this, &AMainCharacterCPP::Punch);
	enhancedInput->BindAction(heavyAttackAction, ETriggerEvent::Started, this, &AMainCharacterCPP::HeavyAttack);
	
	enhancedInput->BindAction(jumpAction, ETriggerEvent::Started, this, &AMainCharacterCPP::Jumping);
	enhancedInput->BindAction(jumpAction, ETriggerEvent::Completed, this, &AMainCharacterCPP::StopJumping);

	
	enhancedInput->BindAction(climbAction, ETriggerEvent::Started, this, &AMainCharacterCPP::SetClimb);
	enhancedInput->BindAction(climbAction, ETriggerEvent::Triggered, this, &AMainCharacterCPP::Climb);
	enhancedInput->BindAction(climbAction, ETriggerEvent::Canceled, this, &AMainCharacterCPP::ResetClimb);
	enhancedInput->BindAction(climbAction, ETriggerEvent::Completed, this, &AMainCharacterCPP::ResetClimb);
	
}

void AMainCharacterCPP::Move(const FInputActionValue& value)
{
	if (inCombo == false && heavyAttacking == false && death == false)
	{
		horizontal = value.Get<float>();
		AddMovementInput(FVector(horizontal, 0, 0));
		
		if (horizontal < 0)
		{
			GetMesh()->SetRelativeRotation(FRotator(0, 90, 0));
		}
		else
		{
			GetMesh()->SetRelativeRotation(FRotator(0, 270, 0));
		
		}
	}
}

void AMainCharacterCPP::StopMovement()
{
	horizontal = 0;
}

void AMainCharacterCPP::Pause(const FInputActionValue& value)
{
	if (death == true)
	{
		return;
	}
	
	if (IsValid(pauseUI))
	{
		ResumeGame();
		return;
	}
	
	if (UGameplayStatics::IsGamePaused(this) || !IsValid(pauseClass))
	{
		return;
	}
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	
	pauseUI = CreateWidget<UUserWidget>(playerController, pauseClass);
	pauseUI->AddToViewport();
	
	if (IsValid(GameplayUI))
	{
		GameplayUI->SetVisibility(ESlateVisibility::Hidden);
	}
	
	UGameplayStatics::SetGamePaused(this, true);
	
	FInputModeGameAndUI inputMode;
	inputMode.SetHideCursorDuringCapture(false);
	playerController->SetInputMode(inputMode);
	playerController->bShowMouseCursor = true;
}

void AMainCharacterCPP::ResumeGame()
{
	if (IsValid(pauseUI))
	{
		pauseUI->RemoveFromParent();
		pauseUI = nullptr;
	}
	
	if (IsValid(GameplayUI))
	{
		GameplayUI->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	
	UGameplayStatics::SetGamePaused(this, false);
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (IsValid(playerController))
	{
		playerController->SetInputMode(FInputModeGameOnly());
		playerController->bShowMouseCursor = false;
	}
}

void AMainCharacterCPP::Punch(const FInputActionValue& value)
{
	
	if (jumping == true || death == true || heavyAttacking == true)
	{
		return;
	}
	
	if (inCombo == false)
	{
		StartCombo(0);

	}
	else
	{
		press += 1;
	}
	
}

void AMainCharacterCPP::FinishCombo(UAnimMontage* animMontage, bool interrupted)
{
	
	if (interrupted == false && press > 0 && combo < 2)
	{
		press -= 1;
		StartCombo(combo + 1);
	}
	else
	{
		combo = 0;
		inCombo = false;
		press = 0;
	}
}


void AMainCharacterCPP::StartCombo(int _step)
{
	
	UAnimMontage* animMontage = nullptr;
	
	if (_step == 0)
	{
		animMontage = punch1Montage;
	}
	else if (_step == 1)
	{
		animMontage = kick1Montage;
	}
	else if (_step == 2)
	{
		animMontage = combo1Montage;
		combo = 0;
	}
	
	if (animMontage == nullptr)
	{
		return;
	}
	
	combo = _step;
	inCombo = true;
	PlayAnimMontage(animMontage);
	
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance == nullptr)
	{
		return;
	}

	// Aqui cuando acaba la animacion se llama a Finish combo y se le dice que al acabar se ejecute el animMontage
	FOnMontageEnded endDelegate;
	endDelegate.BindUObject(this, &AMainCharacterCPP::FinishCombo);
	animInstance->Montage_SetEndDelegate(endDelegate, animMontage);
}


void AMainCharacterCPP::HeavyAttack(const FInputActionValue& value)
{
	if (heavyReady == false || heavyAttacking == true || inCombo == true
		|| jumping == true || death == true || climbing == true || heavyAttackMontage == nullptr)
	{
		return;
	}
	
	heavyAttacking = true;
	horizontal = 0;
	PlayAnimMontage(heavyAttackMontage);
	
	if (heavyCooldown > 0)
	{
		heavyReady = false;
		GetWorld()->GetTimerManager().SetTimer(heavyTimer, this, &AMainCharacterCPP::ResetHeavyAttack, heavyCooldown);
	}
	
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance == nullptr)
	{
		return;
	}
	
	FOnMontageEnded endDelegate;
	endDelegate.BindUObject(this, &AMainCharacterCPP::FinishHeavyAttack);
	animInstance->Montage_SetEndDelegate(endDelegate, heavyAttackMontage);
}

void AMainCharacterCPP::FinishHeavyAttack(UAnimMontage* animMontage, bool interrupted)
{
	heavyAttacking = false;
}

void AMainCharacterCPP::ResetHeavyAttack()
{
	heavyReady = true;
}

void AMainCharacterCPP::Jumping(const FInputActionValue& value)
{
	
	if (combo<1 && heavyAttacking == false && !GetCharacterMovement()->IsFalling())
	{
		Jump();
		jumping = false;
		
		if (!IsValid(audioManager))
		{
			return;
		}
		
		audioManager->PlaySound(jumpSFX, GetActorLocation());
	}
	
	if (GetCharacterMovement()->IsFalling())
	{
		jumping = true;
	}
}

void AMainCharacterCPP::Climb(const FInputActionValue& value)
{
	
	if (climbing == true)
	{
		if (onTrigger == true)
		{
			AddMovementInput(FVector(0, 0, 1), 0.5);
			GetMesh()->SetWorldRotation(FRotator(0, 180, 0));
		}
	} 
	else
	{
		ResetClimb();
	}
}

void AMainCharacterCPP::ResetClimb()
{
	climbing = false;
	GetWorld()->GetTimerManager().ClearTimer(climbSoundTimer);
	GetMesh()->SetWorldRotation(FRotator(0, -90, 0));
}

void AMainCharacterCPP::SetClimb(const FInputActionValue& value)
{
	if (onTrigger == true)
	{
		climbing = true;
		
		StopFallSound();
		
		UCharacterMovementComponent* Movement = GetCharacterMovement();
		Movement->StopMovementImmediately();
		Movement->SetMovementMode(MOVE_Flying);
		
		PlayAnimMontage(climbMontage);
		
		PlayClimbSound();
		GetWorld()->GetTimerManager().SetTimer(climbSoundTimer, this, &AMainCharacterCPP::PlayClimbSound,
			climbSoundInterval, true);
	}
}

void AMainCharacterCPP::OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsValid(OtherActor) || OtherComponent != OtherActor->GetRootComponent())
	{
		return;
	}
	
	if (hitActors.Contains(OtherActor))
	{
		return;
	}
	
	float hitDamage = damage;
	if (heavyAttacking == true)
	{
		hitDamage = heavyDamage;
	}
	
	AEnemy_CPP* enemyController = Cast<AEnemy_CPP>(OtherActor);
	
	if (IsValid(enemyController))
	{
		hitActors.Add(OtherActor);
		enemyController->TakeDamage(hitDamage, combo);
	}
	
	ABoss_CPP* boss = Cast<ABoss_CPP>(OtherActor);
	
	if (IsValid(boss))
	{
		hitActors.Add(OtherActor);
		boss->TakeDamage(hitDamage);
	}
}

void AMainCharacterCPP::OnClimbOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AClimbPlataform_CPP* climbPlataform	= Cast<AClimbPlataform_CPP>(OtherActor);
	if (IsValid(climbPlataform))
	{
		onTrigger = true;
	}
}

void AMainCharacterCPP::OnClimbOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex)
{
	AClimbPlataform_CPP* climbPlataform	= Cast<AClimbPlataform_CPP>(OtherActor);
	if (IsValid(climbPlataform))
	{
		onTrigger = false;
		climbing = false;
		GetWorld()->GetTimerManager().ClearTimer(climbSoundTimer);
		GetMesh()->SetWorldRotation(FRotator(0, 0, 0));
		GetCharacterMovement()->SetMovementMode(MOVE_Falling);
	}

}

void AMainCharacterCPP::PunchCollider()
{
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMainCharacterCPP::FootCollider()
{
	kickCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMainCharacterCPP::KneeCollider()
{
	kneeCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMainCharacterCPP::DesactivateColliders()
{
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	kickCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	kneeCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	hitActors.Empty();
}

void AMainCharacterCPP::PlayAttackSound()
{
	if (IsValid(audioManager))
	{
		audioManager->PlaySound(attackSFX, GetActorLocation());
	}
}

void AMainCharacterCPP::TakeDamage(float _damage)
{
	if (death == true)
	{
		return;
	}
	
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	
	if (IsValid(myGameInstance))
	{
		myGameInstance->life-=_damage;
	
		APlayerController* playerController = Cast<APlayerController>(Controller);
		
		if (IsValid(playerController))
		{
			DisableInput(playerController);
			
			combo = 0;
			
			if (IsValid(GameplayUI))
			{
				if (myGameInstance->life<=0)
				{
					//muerte
					death=true;
					GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
					
					if (GetCharacterMovement()->IsMovingOnGround())
					{
						GetCharacterMovement()->DisableMovement();
					}
					else
					{
						GetCharacterMovement()->SetMovementMode(MOVE_Falling);
					}
					
					DesactivateColliders();
					PlayAnimMontage(deathMontage);
					
					if (IsValid(audioManager))
					{
						audioManager->PlaySound(deathSFX, GetActorLocation());
					}
		
					if (IsValid(deathMontage))
					{
						GetWorld()->GetTimerManager().SetTimer(deathTimer, this, &AMainCharacterCPP::FinishDeath,
							deathMontage->GetPlayLength() - deathMontage->BlendOut.GetBlendTime());
					}
					else
					{
						FinishDeath();
					}
				}
				else
				{
					//hit
					PlayAnimMontage(hitMontage);
		
					GetWorld()->GetTimerManager().SetTimer(timer, this, 
						&AMainCharacterCPP::RecuperarInputs, 1.21f);
		
					if (IsValid(audioManager))
					{
						audioManager->PlaySound(hitSFX, GetActorLocation());
					}
				}	
			}
		}
		
		GameplayUI->UpdateLife();
	}
}

void AMainCharacterCPP::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	
	jumping = false;

	StopFallSound();

	if (IsValid(audioManager))
	{
		audioManager->PlaySound(landSFX, GetActorLocation());
	}
	
	if (death == true)
	{
		GetCharacterMovement()->DisableMovement();
	}
}

void AMainCharacterCPP::FinishDeath()
{
	GetMesh()->bPauseAnims = true;
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (IsValid(playerController) && IsValid(deathClass))
	{
		UUserWidget* deathUI = CreateWidget<UUserWidget>(playerController, deathClass);
		deathUI->AddToViewport();
	}
}

void AMainCharacterCPP::PlayClimbSound()
{
	if (IsValid(audioManager))
	{
		audioManager->PlaySound(climbSFX, GetActorLocation());
	}
}

void AMainCharacterCPP::StopFallSound()
{
	if (IsValid(fallSound))
	{
		fallSound->Stop();
	}
	fallSoundPlayed = false;
}

void AMainCharacterCPP::RecuperarInputs()
{
	APlayerController* playerController = Cast<APlayerController>(Controller);
	EnableInput(playerController);
}

void AMainCharacterCPP::GetCollectionables(ACollectionable_CPP* tennisBall)
{
	UMyGameInstance* GameInstance = Cast<UMyGameInstance>(GetGameInstance());
	GameInstance->collectionable += 1;
	GameplayUI->UpdateCollectionableText();
}

void AMainCharacterCPP::GetHealth(float _cura)
{
	UMyGameInstance* GameInstance = Cast<UMyGameInstance>(GetGameInstance());
	
	if (!IsValid(GameInstance))
	{
		return;
	}
	
	GameInstance->life = FMath::Min(GameInstance->life + _cura, GameInstance->maxLife);
	
	if (IsValid(GameplayUI))
	{
		GameplayUI->UpdateLife();
	}
}

