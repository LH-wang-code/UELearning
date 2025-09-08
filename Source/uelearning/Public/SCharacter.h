// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SCharacter.generated.h"


class UCameraComponent;
class USpringArmComponent;
class USInteractionActorComponent;
class UAnimMontage;

class USAttributeComponent;

class USActionComponent;
class USActionEffect_Rage;
UCLASS()
class UELEARNING_API ASCharacter : public ACharacter
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere,Category="Attack")
	UAnimMontage* AttackAnim;


	//FTimerHandle TimerHandle_PrimaryAttack;
	//FTimerHandle TimerHandle_BlackholeAttack;
	//FTimerHandle TimerHandle_Dash;

	

public:
	// Sets default values for this character's properties
	ASCharacter();

protected:

	UPROPERTY(VisibleAnywhere);
	USpringArmComponent* SpringArmComp;

	UPROPERTY(VisibleAnywhere);
	UCameraComponent* CameraComp;

	UPROPERTY(VisibleAnywhere);
	USInteractionActorComponent* InteractionComp;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category ="Components");
	USAttributeComponent* AttributeComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components");
	USActionComponent* ActionComp;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Jumping();
	void PrimaryAttack();
	//void PrimaryAttack_TimeElapsed();
	//void StopJumping();
	void PrimaryInteraction();
	void SprintStart();
	void SprintStop();
	UFUNCTION(Exec)
	void HealSelf(float Value = 100);
	
	UPROPERTY(EditAnywhere,Category="Attack") 
	TSubclassOf<AActor>ProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Attack")
	TSubclassOf<AActor>BlackHoleProjectileClass;
	UPROPERTY(EditAnywhere, Category = "Attack")
	TSubclassOf<AActor>DashProjectileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<USActionEffect_Rage>RageActionClass;


	void BlackHoleAttack();

	void Dash();
	//void SpawnProjectile(TSubclassOf<AActor>ClassToSpawn);
	
	//void BlackholeAttack_TimeElapsed();
	
	//void Dash_TimeElapsed();

	UFUNCTION()
	void OnHealthChanged(AActor* InstigatorActor, USAttributeComponent* OwningComp, float NewHealth, float Delta);
	virtual void PostInitializeComponents() override;


	virtual FVector GetPawnViewLocation()const override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
