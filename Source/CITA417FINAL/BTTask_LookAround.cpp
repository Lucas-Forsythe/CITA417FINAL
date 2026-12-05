#include "BTTask_LookAround.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/Pawn.h"

UBTTask_LookAround::UBTTask_LookAround()
{
	NodeName = TEXT("Look Around");
}

EBTNodeResult::Type UBTTask_LookAround::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AI = OwnerComp.GetAIOwner();
	APawn* Pawn = AI ? AI->GetPawn() : nullptr;
	if (!Pawn) return EBTNodeResult::Failed;

	const float Yaw = Pawn->GetActorRotation().Yaw + FMath::FRandRange(-MaxYawOffset, MaxYawOffset);
	const FVector Dir = FRotator(0.f, Yaw, 0.f).Vector();

	// Default priority: movement and seeing the player both override it, so it never fights them
	AI->SetFocalPoint(Pawn->GetActorLocation() + Dir * 1000.f, EAIFocusPriority::Default);
	return EBTNodeResult::Succeeded;
}