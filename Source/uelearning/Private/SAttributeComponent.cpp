// Fill out your copyright notice in the Description page of Project Settings.


#include "SAttributeComponent.h"
#include "SGameModeBase.h"
// Sets default values for this component's properties



static TAutoConsoleVariable<float>CVarDamageMultiplier(TEXT("su.DamageMultiplier"), 1.0f, TEXT("Globle Damage Multiplier for attributecomponents."), ECVF_Cheat);

USAttributeComponent::USAttributeComponent()
{
	HealthMax = 100;
	Health = HealthMax;
}

bool USAttributeComponent::ApplyHealthChange(AActor* InstigatorActor,float delta)
{
	if (!GetOwner()->CanBeDamaged())
	{
		return false;
	}
	if (delta < 0.0f)
	{
		float DamageMultiplier = CVarDamageMultiplier.GetValueOnGameThread();
		delta *= DamageMultiplier;
	}
	float OldHealth = Health;
	Health = FMath::Clamp(Health + delta, 0.0f, HealthMax);
	float ActualDelta = Health - OldHealth;
	OnHealthChanged.Broadcast(InstigatorActor, this, Health, ActualDelta);

	if (ActualDelta < 0.0f && Health == 0.0f)
	{
		ASGameModeBase* GMB = GetWorld()->GetAuthGameMode<ASGameModeBase>();
		if (GMB)
		{
			GMB->OnActorKilled(GetOwner(), InstigatorActor);
		}
	}

	return ActualDelta != 0;

}
bool USAttributeComponent::Kill(AActor* InstigatorActor)
{
	return ApplyHealthChange(InstigatorActor, -GetHealthMax());
}
bool USAttributeComponent::IsHealthMax()
{
	return Health == HealthMax;

}

float USAttributeComponent::GetHealthMax()
{
	return HealthMax;

}
float USAttributeComponent::GetHealth()
{
	return Health;

}
bool USAttributeComponent::IsAlive()
{
	return Health > 0.0f;

}
USAttributeComponent* USAttributeComponent::GetAttributes(AActor* FromActor)
{
	if (FromActor)
	{
		return Cast<USAttributeComponent>(FromActor->GetComponentByClass(USAttributeComponent::StaticClass()));
	}
	return nullptr;

}
bool USAttributeComponent::ActorIsAlive(AActor* Actor)
{
	USAttributeComponent* AttributeComp = GetAttributes(Actor);
	if (AttributeComp)
	{
		return AttributeComp->IsAlive();
	}
	return false;
	                                    
}


