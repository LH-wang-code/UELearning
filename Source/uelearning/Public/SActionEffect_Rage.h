// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SAction.h"
#include "SActionEffect_Rage.generated.h"
class USAttributeComponent;
/**
 * 
 */
UCLASS()
class UELEARNING_API USActionEffect_Rage : public USAction
{
	GENERATED_BODY()
public:

	void StartAction_Implementation(AActor* Instigator)override;
	void StopAction_Implementation(AActor* Instigator)override;

	USActionEffect_Rage();
protected:
	FTimerHandle DurationHandle;
	FTimerHandle PeriodHandle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	float Duration;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	float Period;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	float DamageMultiplier;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	int32 MaxStacks;

	float OriginalDamage;

	UFUNCTION(BlueprintCallable, Category = "Effect")
	void OnHealthChanged(AActor* InstigatorActor, USAttributeComponent* OwningComp, float NewHealth, float Delta);

private:
	int32 CurrentStacks = 0;




};
