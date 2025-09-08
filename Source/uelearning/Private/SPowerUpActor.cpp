// Fill out your copyright notice in the Description page of Project Settings.


#include "SPowerUpActor.h"
#include "SGamePlayInterface.h" 
#include "Components/SphereComponent.h"



// Sets default values
ASPowerUpActor::ASPowerUpActor()
{

	SphereComp = CreateDefaultSubobject<USphereComponent>("SphereComp");
	SphereComp->SetCollisionProfileName("PowerUp");
	SphereComp->OnComponentBeginOverlap.AddDynamic(this, &ASPowerUpActor::OnSphereOverlap);
	RootComponent = SphereComp;

	ResPawnTime = 10.0f;


}
void ASPowerUpActor::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (OtherPawn)
	{
		ISGamePlayInterface::Execute_Interact(this, OtherPawn);
	}
}

void ASPowerUpActor::ShowPowerup()
{
	SetPowerState(true);
}


void ASPowerUpActor::HideAndCoolDawnPowerup()
{
	SetPowerState(false);
	GetWorldTimerManager().SetTimer(TimerHandle_ResPawnTime, this, &ASPowerUpActor::ShowPowerup, ResPawnTime);


}


void ASPowerUpActor::SetPowerState(bool bNewIsAlive)
{
	SetActorEnableCollision(bNewIsAlive);
	RootComponent->SetVisibility(bNewIsAlive, true);
}

void ASPowerUpActor::Interact_Implementation(APawn* InstigatorPawn)
{
	//
}
