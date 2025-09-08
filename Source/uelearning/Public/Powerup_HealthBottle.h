// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SPowerUpActor.h"
#include "SAttributeComponent.h"
#include "Powerup_HealthBottle.generated.h"

class UStaticMeshComponent;
class USAttributeComponent;

/**
 * 
 */
UCLASS()
class UELEARNING_API APowerup_HealthBottle : public ASPowerUpActor
{
	GENERATED_BODY()
	

public:
	APowerup_HealthBottle();

protected:
	UPROPERTY(VisibleAnywhere);
	UStaticMeshComponent* MeshComp;
	void Interact_Implementation(APawn* InstigatorPawn)override;
	int32 CreditsMost;
};
