
#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "AudioManager_CPP.h"
#include "MainCharacterCPP.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Enemy_CPP.generated.h"

UCLASS()
class PLATAFORMAS25D_API AEnemy_CPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy_CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float speed;
	UPROPERTY(EditAnywhere, Category = Stats)
	float life;
	UPROPERTY(EditAnywhere, Category = Stats)
	float damage;
	UPROPERTY(EditAnywhere, Category = Stats)
	float stopDistance = 60;
	
	
	bool OnHit;
	bool IsPunching;
	bool PlayerDetected;
	bool PlayerHit;
	
	FTimerHandle PunchTimer;
	FTimerHandle DeathTimer;
	
	AMainCharacterCPP* player;
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchLeftCollider;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchRightCollider;
	
	UPROPERTY(EditAnywhere)
	UPawnSensingComponent* pawnSensing;
	
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punching;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* hit;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* deathMontage;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* hitSFX;
	
	UAudioManager_CPP* audioManager;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnWatchPawn(APawn* Pawn);
	
	UFUNCTION()
	void OnTouchPawn(FAIRequestID aiID, EPathFollowingResult::Type result);
	
	void Attack();
	void FinishAttack();
	
	void TakeDamage(float _damage, int _combo);
	void FinishHit();
	void FinishDeath();
	
	void AttackColliderLeft();
	void AttackColliderRight();
	void DesactivateCollider();

};
