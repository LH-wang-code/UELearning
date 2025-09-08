// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/SBTService_CheckAttackRange.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AI/SAIController.h"
void  USBTService_CheckAttackRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);


	//check the distance
	UBlackboardComponent* BlackComp = OwnerComp.GetBlackboardComponent();
	if (ensure(BlackComp))
	{
		AActor* MyActor = Cast<AActor>(BlackComp->GetValueAsObject("MoveToActor"));

		if (MyActor)
		{
			AAIController* MyController = OwnerComp.GetAIOwner();
			if (ensure(MyController))
			{
				APawn* AIPawn = MyController->GetPawn();
				if (ensure(AIPawn))
				{
					float Dist = FVector::Distance(MyActor->GetActorLocation(), AIPawn->GetActorLocation());
					bool WithinDist = Dist < 2000.0f;

					BlackComp->SetValueAsBool(AttackSelectorKey.SelectedKeyName, WithinDist);



					bool bHasLOS = false;
					if (WithinDist)
					{
						bHasLOS = MyController->LineOfSightTo(MyActor);
					}


				}
			}


		}
	}

}