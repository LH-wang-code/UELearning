// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "SBTService_CheckService.generated.h"

/**
 * 
 */
UCLASS()
class UELEARNING_API USBTService_CheckService : public UBTService
{
	GENERATED_BODY()
	
public:
	USBTService_CheckService();
protected:
	UPROPERTY(EditAnyWhere,Category="AI")
	float LowHealthPercent;
	UPROPERTY(EditAnywhere, Category = "AI")
	FBlackboardKeySelector LowHealthKey;

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;


};
