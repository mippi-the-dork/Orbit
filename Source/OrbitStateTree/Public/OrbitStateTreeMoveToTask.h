#pragma once

#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "OrbitAISurfaceNavigation.h"
#include "OrbitStateTreeMoveToTask.generated.h"

class AAIController;
class AActor;
class UOrbitAIPathFollowerComponent;

/** Parameters have editable defaults and optional StateTree bindings; none is implicitly required. */
USTRUCT(BlueprintType)
struct ORBITSTATETREE_API FOrbitStateTreeMoveToInstanceData
{
    GENERATED_BODY()

    /** Optional controller binding. Without one the StateTree AIController owner is used. */
    UPROPERTY(EditAnywhere, Category="Input", meta=(Parameter))
    TObjectPtr<AAIController> Controller = nullptr;

    /** Optional moving target; when provided this overrides Destination. */
    UPROPERTY(EditAnywhere, Category="Input", meta=(Parameter))
    TObjectPtr<AActor> TargetActor = nullptr;

    UPROPERTY(EditAnywhere, Category="Input", meta=(Parameter))
    FVector Destination = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, Category="Input", meta=(Parameter))
    FVector SphereCenter = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, Category="Input", meta=(Parameter, ClampMin="100.0"))
    float SurfaceRadius = 1000.0f;

    UPROPERTY(EditAnywhere, Category="Parameter")
    FOrbitSphericalNavigationSettings NavigationSettings;

    /** A StateTree task may abort only the request it started. */
    UPROPERTY(Transient)
    int32 OwnedRequestId = 0;

    UPROPERTY(Transient)
    TWeakObjectPtr<UOrbitAIPathFollowerComponent> OwnedFollower;
};

/** Native StateTree Move To adapter; does not replace StateTree or Unreal's native AI. */
USTRUCT(meta=(DisplayName="Orbit Move to Location", Category="Orbit|AI"))
struct ORBITSTATETREE_API FOrbitStateTreeMoveToTask : public FStateTreeTaskCommonBase
{
    GENERATED_BODY()

    using FInstanceDataType = FOrbitStateTreeMoveToInstanceData;

    FOrbitStateTreeMoveToTask();
    virtual const UStruct* GetInstanceDataType() const override;
    virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context,
        const FStateTreeTransitionResult& Transition) const override;
    virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, float DeltaTime) const override;
    virtual void ExitState(FStateTreeExecutionContext& Context,
        const FStateTreeTransitionResult& Transition) const override;

    /** Pure request ownership/status translation, exposed for native verification. */
    static EStateTreeRunStatus EvaluateRequest(const UOrbitAIPathFollowerComponent* Follower, int32 RequestId);
};
