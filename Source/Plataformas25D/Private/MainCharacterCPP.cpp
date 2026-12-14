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
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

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
	
	GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Orange, TEXT("Hola nena que tal"));
	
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
	
	enhancedInput->BindAction(jumpAction, ETriggerEvent::Started, this, &AMainCharacterCPP::Jumping);
	enhancedInput->BindAction(jumpAction, ETriggerEvent::Completed, this, &AMainCharacterCPP::StopJumping);

	
	enhancedInput->BindAction(climbAction, ETriggerEvent::Started, this, &AMainCharacterCPP::SetClimb);
	enhancedInput->BindAction(climbAction, ETriggerEvent::Triggered, this, &AMainCharacterCPP::Climb);
	enhancedInput->BindAction(climbAction, ETriggerEvent::Canceled, this, &AMainCharacterCPP::ResetClimb);
	enhancedInput->BindAction(climbAction, ETriggerEvent::Completed, this, &AMainCharacterCPP::ResetClimb);
	
}

void AMainCharacterCPP::Move(const FInputActionValue& value)
{
	if (inCombo == false && death == false)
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
}

void AMainCharacterCPP::Punch(const FInputActionValue& value)
{
	
	if (jumping == true || death == true)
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


void AMainCharacterCPP::Jumping(const FInputActionValue& value)
{
	
	if (combo<1 && !GetCharacterMovement()->IsFalling())
	{
		Jump();
		jumping = false;
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, 
			FColor::Yellow, TEXT("Jumping"));
		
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
	GetMesh()->SetWorldRotation(FRotator(0, -90, 0));
}

void AMainCharacterCPP::SetClimb(const FInputActionValue& value)
{
	if (onTrigger == true)
	{
		climbing = true;
		UCharacterMovementComponent* Movement = GetCharacterMovement();
		Movement->StopMovementImmediately();
		Movement->SetMovementMode(MOVE_Flying);
		
		PlayAnimMontage(climbMontage);
		
		if (IsValid(audioManager))
		{
			audioManager->PlaySound(climbSFX, GetActorLocation());
		}
	}
}

void AMainCharacterCPP::OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AEnemy_CPP* enemyController = Cast<AEnemy_CPP>(OtherActor);
	
	if (IsValid(enemyController))
	{
		enemyController->TakeDamage(damage, combo);
	}
	
	ABoss_CPP* boss = Cast<ABoss_CPP>(OtherActor);
	
	if (IsValid(boss))
	{
		boss->TakeDamage(damage);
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
}

void AMainCharacterCPP::TakeDamage(float _damage)
{
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	
	GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Yellow, "Metodo valid");

	
	if (IsValid(myGameInstance))
	{
		GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Yellow, "Instance valid");
		
		myGameInstance->life-=_damage;
	
		APlayerController* playerController = Cast<APlayerController>(Controller);
		
		if (IsValid(playerController))
		{
			DisableInput(playerController);
			
			GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Yellow, "Controller valid");
			
			combo = 0;
			
			if (IsValid(GameplayUI))
			{
				GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Yellow, "Gameplay valid");
				
				if (myGameInstance->life<=0)
				{
					//muerte
					death=true;
					GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
					PlayAnimMontage(deathMontage);
		
					//UI de GameOver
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
	
	//Acceder a la UI y actualizar barra de vida
	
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


