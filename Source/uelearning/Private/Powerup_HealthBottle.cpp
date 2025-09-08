// Fill out your copyright notice in the Description page of Project Settings.


#include "Powerup_HealthBottle.h"

#include "SAttributeComponent.h"
#include "SPlayerState.h"
APowerup_HealthBottle::APowerup_HealthBottle()
{
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("MeshComp");
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshComp->SetupAttachment(RootComponent);
	CreditsMost = 50;
}

void APowerup_HealthBottle::Interact_Implementation(APawn* InstigatorPawn)
{
	if (!ensure(InstigatorPawn))
	{
		return;

	}
	USAttributeComponent* AttributeComp = USAttributeComponent::GetAttributes(InstigatorPawn);
	//USAttributeComponent* AttributeComp = Cast<USAttributeComponent>(InstigatorPawn->GetComponentByClass(USAttributeComponent::StaticClass()));
	if (ensure(AttributeComp) && !AttributeComp->IsHealthMax())
	{
		//if (ASPlayerState* PS = InstigatorPawn->GetPlayerState<ASPlayerState>())
		//{
			//PS->RemoveCredits(CreditsMost)
			if (AttributeComp->ApplyHealthChange(this, AttributeComp->GetHealthMax()))
			{
				HideAndCoolDawnPowerup();
			}
		//}
	}
}