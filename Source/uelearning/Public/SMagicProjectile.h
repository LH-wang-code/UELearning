// Fill out your copyright notice in the Description page of Project   Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "SMagicProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UParticleSystemComponent;
class USActionEffect;
UCLASS()
class UELEARNING_API ASMagicProjectile : public AActor
{
	GENERATED_BODY()
	
public:	                                                             
	// Sets default values for this actor's properties
	ASMagicProjectile();

protected:
	UPROPERTY(EditAnywhere, Category = "Damage")
	TSubclassOf<USActionEffect>BurningActionClass;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	USphereComponent* SphereComp;
	UPROPERTY(EditDefaultsOnly)
	UParticleSystem* ImpactVFX;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UProjectileMovementComponent* MovementComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UParticleSystemComponent* EffectComp;
	UPROPERTY(EditAnywhere,Category="Damage")
	float Damageamount = -20.0f;
	UPROPERTY(EditAnywhere, Category = "Damage")
	FGameplayTag ParryTag;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnActorOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Explode();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
