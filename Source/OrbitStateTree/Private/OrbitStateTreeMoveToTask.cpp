#include "OrbitStateTreeMoveToTask.h"
#include "OrbitAIBlueprintLibrary.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"
#include "OrbitAIPathFollowerComponent.h"
#include "StateTreeExecutionContext.h"

FOrbitStateTreeMoveToTask::FOrbitStateTreeMoveToTask()
{
    bShouldCallTick = true;
    bConsideredForCompletion = true;
}

const UStruct* FOrbitStateTreeMoveToTask::GetInstanceDataType() const
{
    return FInstanceDataType::StaticStruct();
}

EStateTreeRunStatus FOrbitStateTreeMoveToTask::EvaluateRequest(
    const UOrbitAIPathFollowerComponent* Follower, int32 RequestId)
{
    if (!IsValid(Follower) || RequestId <= 0 || Follower->MoveRequestId != RequestId)
    {
        // Another task/Blueprint has replaced the request. Never take ownership of it.
        return EStateTreeRunStatus::Failed;
    }
    switch (Follower->LastMoveResult)
    {
        case EOrbitAIMoveResult::Succeeded: return EStateTreeRunStatus::Succeeded;
        case EOrbitAIMoveResult::InProgress:
            return Follower->bFollowingPath ? EStateTreeRunStatus::Running : EStateTreeRunStatus::Failed;
        default: return EStateTreeRunStatus::Failed;
    }
}

bool FOrbitStateTreeMoveToTask::IsExecutionOwnerCurrent(AAIController* Controller,
    const APawn* Pawn, const UOrbitAIPathFollowerComponent* Follower)
{
    return IsValid(Controller) && IsValid(Pawn) && IsValid(Follower)
        && Controller->GetPawn() == Pawn && Follower->GetOwner() == Pawn
        && UOrbitAIBlueprintLibrary::GetOrbitFollower(Controller) == Follower;
}

EStateTreeRunStatus FOrbitStateTreeMoveToTask::EnterState(
    FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
    FInstanceDataType& Data = Context.GetInstanceData(*this);
    Data.OwnedRequestId = 0;
    Data.OwnedFollower.Reset();
    Data.OwnedController.Reset();
    Data.OwnedPawn.Reset();
    AAIController* Controller = Data.Controller.Get();
    if (!IsValid(Controller))
    {
        // UStateTreeAIComponent runs with the controller as execution owner.
        // Explicit Controller input still wins, but authored AI StateTrees no
        // longer need a redundant self binding to use an Orbit movement task.
        Controller = Cast<AAIController>(Context.GetOwner());
    }
    if (!IsValid(Controller)) return EStateTreeRunStatus::Failed;
    UOrbitAIPathFollowerComponent* Follower = UOrbitAIBlueprintLibrary::GetOrbitFollower(Controller);
    if (!IsValid(Follower) || !IsExecutionOwnerCurrent(Controller, Controller->GetPawn(), Follower))
        return EStateTreeRunStatus::Failed;
    APawn* StartingPawn = Controller->GetPawn();
    int32 StartedId = 0;
    const bool bStarted = IsValid(Data.TargetActor.Get())
        ? UOrbitAIBlueprintLibrary::MoveToActor(Controller, Data.TargetActor.Get(),
            Data.SphereCenter, Data.SurfaceRadius, Data.NavigationSettings, StartedId)
        : UOrbitAIBlueprintLibrary::MoveToLocation(Controller, Data.Destination,
            Data.SphereCenter, Data.SurfaceRadius, Data.NavigationSettings, StartedId);
    if (!bStarted) return EStateTreeRunStatus::Failed;
    Data.OwnedRequestId = StartedId;
    Data.OwnedFollower = Follower;
    Data.OwnedController = Controller;
    Data.OwnedPawn = StartingPawn;
    return EvaluateRequest(Follower, Data.OwnedRequestId);
}

EStateTreeRunStatus FOrbitStateTreeMoveToTask::Tick(
    FStateTreeExecutionContext& Context, float DeltaTime) const
{
    const FInstanceDataType& Data = Context.GetInstanceData(*this);
    // A generic AAIController can change possession without Orbit's specialized
    // OnUnPossess hook. Never allow a stale StateTree to finish the old pawn's move.
    // ExitState will abort only our request ID, not a replacement request.
    if (!IsExecutionOwnerCurrent(Data.OwnedController.Get(), Data.OwnedPawn.Get(),
        Data.OwnedFollower.Get()))
    {
        return EStateTreeRunStatus::Failed;
    }
    return EvaluateRequest(Data.OwnedFollower.Get(), Data.OwnedRequestId);
}

void FOrbitStateTreeMoveToTask::ExitState(
    FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
    FInstanceDataType& Data = Context.GetInstanceData(*this);
    if (UOrbitAIPathFollowerComponent* Follower = Data.OwnedFollower.Get())
    {
        if (EvaluateRequest(Follower, Data.OwnedRequestId) == EStateTreeRunStatus::Running)
        {
            Follower->AbortMoveRequest(Data.OwnedRequestId);
        }
    }
    Data.OwnedRequestId = 0;
    Data.OwnedFollower.Reset();
    Data.OwnedController.Reset();
    Data.OwnedPawn.Reset();
}
