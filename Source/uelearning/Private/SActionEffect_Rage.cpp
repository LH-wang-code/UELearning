// Fill out your copyright notice in the Description page of Project Settings.


#include "SActionEffect_Rage.h"
#include "SAttributeComponent.h"
#include "SAction.h"
#include "SActionComponent.h"
#include "SGameplayFunctionLibrary.h"
#include "Logging/LogMacros.h"
USActionEffect_Rage::USActionEffect_Rage()
{
	DamageMultiplier = 10.0f;
	Duration = 0.0f;
	Period = 0.0f;
	MaxStacks = 3;
	OriginalDamage = 0.0f;

}

void USActionEffect_Rage::StartAction_Implementation(AActor* Instigator)
{
	Super::StartAction_Implementation(Instigator);
	CurrentStacks = 1;
	//USAttributeComponent* Comp = USAttributeComponent::GetAttributes(Instigator);
	USAttributeComponent* Comp = USAttributeComponent::GetAttributes(GetOwningComponent()->GetOwner());
	UE_LOG(LogTemp, Log, TEXT("StartAction Of Effect_Rage!!!!"));
	if (Comp)
	{
		UE_LOG(LogTemp, Log, TEXT("Comp Is Valid!!!!"));

		Comp->OnHealthChanged.AddDynamic(this, &USActionEffect_Rage::OnHealthChanged);
	}
}
void USActionEffect_Rage::StopAction_Implementation(AActor* Instigator)
{
	Super::StopAction_Implementation(Instigator);
	//USAttributeComponent* Comp = USAttributeComponent::GetAttributes(Instigator);
	USAttributeComponent* Comp = USAttributeComponent::GetAttributes(GetOwningComponent()->GetOwner());
	if (Comp)
	{
		Comp->OnHealthChanged.RemoveDynamic(this, &USActionEffect_Rage::OnHealthChanged);
	}
	CurrentStacks = 0;
}

 
void USActionEffect_Rage::OnHealthChanged(AActor* InstigatorActor, USAttributeComponent* OwningComp, float NewHealth, float Delta)
{
	if (!GetOwningComponent() || !GetOwningComponent()->GetOwner())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid owning component or owner!"));
		return;
	}
	AActor* OwningActor = GetOwningComponent()->GetOwner();
	UE_LOG(LogTemp, Warning, TEXT("Owner: %s, Instigator: %s"),*GetNameSafe(OwningActor), *GetNameSafe(InstigatorActor));

	if (Delta < 0.0f&&OwningActor!=InstigatorActor)
	{
		int32 ReflectedAmount = FMath::RoundToInt(Delta * DamageMultiplier);
		ReflectedAmount = FMath::Abs(ReflectedAmount);
		ReflectedAmount = FMath::Max(1, ReflectedAmount);
		if (ReflectedAmount == 0)
		{
			return;
		}
		USGameplayFunctionLibrary::ApplyDamage(OwningActor, InstigatorActor, ReflectedAmount);
	}
}
