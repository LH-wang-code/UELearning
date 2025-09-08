// Fill out your copyright notice in the Description page of Project Settings.


#include "SDashProjectile.h"

#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"




ASDashProjectile::ASDashProjectile()
{
	TeleportDelay = 0.2f;
	DetonateDelay = 0.2f;

	MovementComp->InitialSpeed = 6000.0f;

}


void ASDashProjectile::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(TimerHandle_DelayedDetonate, this, &ASDashProjectile::Explode, DetonateDelay);

}

void ASDashProjectile::Explode_Implementation()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_DelayedDetonate);
	UGameplayStatics::SpawnEmitterAtLocation(this, ImpactVFX, GetActorLocation(), GetActorRotation());
	EffectComp->DeactivateSystem();
	MovementComp->StopMovementImmediately();
	SetActorEnableCollision(false);


	FTimerHandle TimerHandle_Delaydieleport;
	GetWorldTimerManager().SetTimer(TimerHandle_Delaydieleport, this, &ASDashProjectile::TeleportInsigator, TeleportDelay);

}

void ASDashProjectile::TeleportInsigator()
{

	AActor* ActorToteleport = GetInstigator();
	if (ensure(ActorToteleport))
	{
		ActorToteleport->TeleportTo(GetActorLocation(), ActorToteleport->GetActorRotation(), false, false);

	}


}