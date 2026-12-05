#include "BTTask_FindPatrolPoint.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTTask_FindPatrolPoint::UBTTask_FindPatrolPoint()
{
	NodeName = TEXT("Find Patrol Point");
	HomeKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindPatrolPoint, HomeKey));
	PatrolLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindPatrolPoint, PatrolLocationKey));
}

EBTNodeResult::Type UBTTask_FindPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AI = OwnerComp.GetAIOwner();
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!AI || !BB) return EBTNodeResult::Failed;

	UNavigationSystemV1* Nav = UNavigationSystemV1::GetCurrent(AI->GetWorld());
	if (!Nav)
	{
		UE_LOG(LogTemp, Warning, TEXT("FindPatrolPoint: no navigation system (is there a NavMeshBoundsVolume?)"));
		return EBTNodeResult::Failed;
	}

	// Snap the saved home to the navmesh first (it may have been recorded in mid-air)
	FVector Origin = BB->GetValueAsVector(HomeKey.SelectedKeyName);
	FNavLocation Projected;
	if (Nav->ProjectPointToNavigation(Origin, Projected, FVector(500.f, 500.f, 2000.f)))
	{
		Origin = Projected.Location;
	}

	FNavLocation Result;
	if (Nav->GetRandomReachablePointInRadius(Origin, PatrolRadius, Result))
	{
		BB->SetValueAsVector(PatrolLocationKey.SelectedKeyName, Result.Location);
		return EBTNodeResult::Succeeded;
	}

	UE_LOG(LogTemp, Warning, TEXT("FindPatrolPoint: no navmesh point near %s (is it inside the Nav Mesh Bounds Volume?)"), *Origin.ToString());
	return EBTNodeResult::Failed;
}