// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "MainCharacterCPP.generated.h"

class UInputMappingContext;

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
	bool death;
	bool jumping;
	float horizontal;
	
	UPROPERTY(EditAnywhere, Category = Components)
	UCameraComponent* camera;
	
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
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move(const FInputActionValue& value);
	void StopMovement();
	void Pause(const FInputActionValue& value);
	void Punch(const FInputActionValue& value);
	void Jumping(const FInputActionValue& value);
	void StopJumping();
	void Climb(const FInputActionValue& value);
	
};
