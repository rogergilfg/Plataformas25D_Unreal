// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "AudioManager_CPP.h"
#include "MainCharacterCPP.h"
#include "Blueprint/UserWidget.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Boss_CPP.generated.h"

UCLASS()
class PLATAFORMAS25D_API ABoss_CPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABoss_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	
	UPROPERTY(EditAnywhere, Category = Stats)
	float life = 100;
	//Cuando la vida baja hasta aqui, saca la escoba
	UPROPERTY(EditAnywhere, Category = Stats)
	float lifeModeBoss = 30;
	//Lo que quita con la mano
	UPROPERTY(EditAnywhere, Category = Stats)
	float damage = 3;
	//Lo que quita con la escoba
	UPROPERTY(EditAnywhere, Category = Stats)
	float bossDamage = 8;
	
	float maxLife;
	bool OnHit;
	bool IsPunching;
	bool PlayerDetected;
	bool ModeBoss; //Segunda fase, con la escoba en la mano
	bool OnTransition; //Esta sacando la escoba
	
	FTimerHandle PunchTimer;
	FTimerHandle HitTimer;
	FTimerHandle TransitionTimer;
	
	UPROPERTY()
	AMainCharacterCPP* player;
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchRightCollider;
	UPROPERTY(EditAnywhere, Category = Components)
	UStaticMeshComponent* escobaCintura;
	UPROPERTY(EditAnywhere, Category = Components)
	UStaticMeshComponent* escobaMano;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* escobaCollider;
	
	UPROPERTY(EditAnywhere)
	UPawnSensingComponent* pawnSensing;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punching;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punchingEscoba;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* sacarEscoba;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* hit;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* hitSFX;
	
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUserWidget> winClass;
	
	UAudioManager_CPP* audioManager;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnEscobaBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnWatchPawn(APawn* Pawn);
	
	UFUNCTION()
	void OnTouchPawn(FAIRequestID aiID, EPathFollowingResult::Type result);
	
	void Attack();
	void FinishAttack();
	
	void TakeDamage(float _damage);
	void FinishHit();
	void Die();
	
	void StartTransition();
	void FinishTransition();
	
	//Estas las llaman los notifies de las animaciones, desde BossAnimInstanceCPP
	void AttackColliderRight();
	void AttackColliderEscoba();
	void DesactivateColliders();
	void CambiarEscoba();
};
