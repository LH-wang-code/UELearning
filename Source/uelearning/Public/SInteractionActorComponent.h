// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SInteractionActorComponent.generated.h"


class USWorldUserWidget;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UELEARNING_API USInteractionActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	void PrimaryInteract();//Åö×²

public:	
	// Sets default values for this component's properties
	USInteractionActorComponent();

protected:
	UFUNCTION(Server,Reliable)
	void ServerInteract(AActor* InFocus);
	virtual void BeginPlay() override;
	void FindBestInteractable();


	UPROPERTY()
	AActor* FocusedActor;

	UPROPERTY(EditDefaultsOnly,Category="UI")
	TSubclassOf<USWorldUserWidget>DefaultWidgetClass;

	UPROPERTY()
	USWorldUserWidget* DefaultWidgetInstance;
	UPROPERTY(EditDefaultsOnly,Category="Trace")
	float TraceDistance;
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	float TraceRadius;

	UPROPERTY(EditDefaultsOnly, Category = "Trace")

	TEnumAsByte<ECollisionChannel>CollisionChannel;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
