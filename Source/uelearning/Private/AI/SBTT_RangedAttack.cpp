// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/SBTT_RangedAttack.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "SAttributeComponent.h"
#include "SCharacter.h"

USBTT_RangedAttack::USBTT_RangedAttack()
{
	MaxBulletRange = 2.0f;
}

EBTNodeResult::Type USBTT_RangedAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* MyController = OwnerComp.GetAIOwner();
	if (ensure(MyController))
	{
		ACharacter* MyPawn = Cast<ACharacter>(MyController->GetPawn());

		if (MyPawn == nullptr)
		{
			return EBTNodeResult::Failed;

		}
		FVector MuzzleLocation = MyPawn->GetMesh()->GetSocketLocation("Muzzle_Front");
		AActor* MoveToActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject("MoveToActor"));
		if (MoveToActor == nullptr)
		{
			return EBTNodeResult::Failed;
		}

		if (!USAttributeComponent::ActorIsAlive(MoveToActor))
		{
			return EBTNodeResult::Failed;
		}

		FVector Direction = MoveToActor->GetActorLocation() - MuzzleLocation;
		FRotator MuzzleRotation = Direction.Rotation();

		MuzzleRotation.Pitch += FMath::RandRange(0.0f, MaxBulletRange);
		MuzzleRotation.Yaw += FMath::RandRange(-MaxBulletRange, MaxBulletRange);


		FActorSpawnParameters Params;
		
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		Params.Instigator = MyPawn;
		AActor* Proj = GetWorld()->SpawnActor<AActor>(ProjectileClass, MuzzleLocation, MuzzleRotation, Params);
		return Proj? EBTNodeResult::Succeeded: EBTNodeResult::Failed;
	}
	return EBTNodeResult::Failed;
}
