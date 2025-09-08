// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SGamePlayInterface.h"
#include "SItemChest.generated.h"

UCLASS()
class UELEARNING_API ASItemChest : public AActor,public ISGamePlayInterface
{
	GENERATED_BODY()
	

	void Interact_Implementation(APawn* InstigatorPawn);

public:	
	// Sets default values for this actor's properties
	ASItemChest();

	UPROPERTY(VisibleAnywhere)
	float TargetPitch;


protected:

	UPROPERTY(Replicated)
	bool bLidOpened;
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* BaseMesh;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	UStaticMeshComponent* LidMesh;
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	//void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnRep_LidOpened();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
