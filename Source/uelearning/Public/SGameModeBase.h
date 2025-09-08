// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "EnvironmentQuery/EnvQueryTypes.h"

#include "SGameModeBase.generated.h"

class UEnvQuery;
class UEnvQueryInstanceBlueprintWrapper;
class UCurveFloat;

/**
 * 
 */
UCLASS()
class UELEARNING_API ASGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASGameModeBase();

	virtual void StartPlay() override;


	virtual void OnActorKilled(AActor* VictimActor, AActor* Killer);


protected:
	UPROPERTY(EditDefaultsOnly,Category="AI")
	TSubclassOf<AActor>MinionClass;
	UPROPERTY(EditDefaultsOnly,Category="AI")
	UEnvQuery* SpawnBotsQuery;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	UCurveFloat* DifficulatyCurve;

	FTimerHandle TimerHandle_SpawnBots;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float SpawnTimerInterval;
	UFUNCTION()
	void SpawnTimerElasped();
	UFUNCTION()
	void OnQueryCompleted(UEnvQueryInstanceBlueprintWrapper* QueryInstance,EEnvQueryStatus::Type QueryStatus);

	UFUNCTION(Exec)
	void KillAll();

	UFUNCTION()
	void RespawnPlayerElasped(AController* Controller);



};
