
#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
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
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchLeftCollider;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchRightCollider;
	
	UPROPERTY(EditAnywhere)
	UPawnSensingComponent* pawnSensing;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void OnWatchPawn(APawn* Pawn);
	
	UFUNCTION()
	void OnTouchPawn(FAIRequestID aiID, EPathFollowingResult::Type result);
	
};
