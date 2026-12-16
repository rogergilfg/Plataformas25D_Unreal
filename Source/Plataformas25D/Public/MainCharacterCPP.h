// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AudioManager_CPP.h"
#include "Collectionable_CPP.h"
#include "InputAction.h"
#include "UI.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "Components/SphereComponent.h"
#include "MainCharacterCPP.generated.h"

class UInputMappingContext;
class UAudioComponent;
class UAnimMontage;
struct FInputActionValue;

UCLASS() //Macro
class PLATAFORMAS25D_API AMainCharacterCPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMainCharacterCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	

	int combo;
	int press = 0;
	bool death;
	bool jumping;
	float horizontal;
	bool climbing;
	bool onTrigger;
	bool inCombo;
	
	UPROPERTY()
	TArray<AActor*> hitActors;
	
	FTimerHandle timer;
	FTimerHandle timerLife;
	FTimerHandle timerCollectionables;
	FTimerHandle deathTimer;
	FTimerHandle climbSoundTimer;
	
	int collectionableStart;

	UPROPERTY(EditAnywhere, Category = Stats)
	float damage;
	
	UPROPERTY(EditAnywhere, Category = HeavyAttack)
	float heavyDamage = 10;
	UPROPERTY(EditAnywhere, Category = HeavyAttack)
	float heavyCooldown = 5;
	
	bool heavyAttacking;
	bool heavyReady = true;
	FTimerHandle heavyTimer;
	
	UPROPERTY(EditAnywhere, Category = Components)
	UCameraComponent* camera;
	
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchRightCollider;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* kickCollider;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* kneeCollider;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputMappingContext* mappingContext;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* moveAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* pauseAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* punchAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* jumpAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* climbAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* heavyAttackAction;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punch1Montage;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* kick1Montage;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* combo1Montage;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* heavyAttackMontage;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* hitMontage;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* deathMontage;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* climbMontage;
	
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUI> UIClass; //Esto coge una clase
	
	UPROPERTY(EditAnywhere, Category = UI)
	UUI* GameplayUI; //Esto coge un objeto
	
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUserWidget> pauseClass;
	
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUserWidget> deathClass;
	
	UPROPERTY()
	UUserWidget* pauseUI;
	
	UPROPERTY(editAnywhere, Category = Audio)
	USoundCue* walkSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* jumpSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* climbSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* musicSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	float climbSoundInterval = 0.4;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* attackSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* deathSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* hitSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* fallSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* landSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	float fallSoundHeight = 400;
	
	float fallStartZ;
	bool fallSoundPlayed;
	UPROPERTY()
	UAudioComponent* fallSound;

	UAudioManager_CPP* audioManager;
	
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void Landed(const FHitResult& Hit) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move(const FInputActionValue& value);
	void StopMovement();
	void Pause(const FInputActionValue& value);
	void ResumeGame();
	void FinishDeath();
	void StopFallSound();
	void PlayClimbSound();
	void Punch(const FInputActionValue& value);
	UFUNCTION()
	void FinishCombo(UAnimMontage* animMontage, bool interrupted);
	void StartCombo(int _step);
	void HeavyAttack(const FInputActionValue& value);
	UFUNCTION()
	void FinishHeavyAttack(UAnimMontage* animMontage, bool interrupted);
	void ResetHeavyAttack();
	void Jumping(const FInputActionValue& value);
	void Climb(const FInputActionValue& value);
	void ResetClimb();
	void SetClimb(const FInputActionValue& value);
	
	UFUNCTION()
	void OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnClimbOverlapBegin(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnClimbOverlapEnd(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex);
	
	void PunchCollider();
	void FootCollider();
	void KneeCollider();
	void DesactivateColliders();
	void PlayAttackSound();
	
	void TakeDamage(float damage);
	void RecuperarInputs();
	
	void GetCollectionables(ACollectionable_CPP* tennisBall);
	void GetHealth(float _cura);
};
