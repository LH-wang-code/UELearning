// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SGameplayInterface.h"
#include "SPowerUpActor.generated.h"


class USphereComponent;
class ISGamePlayInterface;
UCLASS()
class UELEARNING_API ASPowerUpActor : public AActor,public ISGamePlayInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASPowerUpActor();

protected:

	UPROPERTY(EditAnywhere,Category="PowerUp")
	float ResPawnTime;
	FTimerHandle TimerHandle_ResPawnTime;
	UFUNCTION()
	void ShowPowerup();


	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


	void HideAndCoolDawnPowerup();

	void SetPowerState(bool bNewIsAlive);
	
	UPROPERTY(VisibleAnywhere,Category="Components")
	USphereComponent* SphereComp;
public:	

	void Interact_Implementation(APawn* InstigatorPawn)override;


};
