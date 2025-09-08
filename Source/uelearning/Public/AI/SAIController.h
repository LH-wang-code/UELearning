// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "SAIController.generated.h"

/**
 * 
 */


class UBehaviorTree;
class UAIPerceptionComponent;
UCLASS()
class UELEARNING_API ASAIController : public AAIController
{
	GENERATED_BODY()
	
protected:



	UPROPERTY(EditDefaultsOnly,Category="AI")
	UBehaviorTree *BehaviorTree;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="AI")
	UAIPerceptionComponent* PerceptionComp;


	virtual void BeginPlay()override;

public:
	ASAIController();



};
