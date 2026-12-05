#pragma once

#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "OrbitAISurfaceNavigation.h"
#include "OrbitStateTreeMoveToTask.generated.h"

class AAIController;
class APawn;
class AActor;
class UOrbitAIPathFollowerComponent;

/** Parameters have editable defaults and optional StateTree bindings; none is implicitly required. */
USTRUCT(BlueprintType)
struct ORBITSTATETREE_API FOrbitStateTreeMoveToInstanceData
{
    GENERATED_BODY()

    /** Optional controller binding. Without one the StateTree AIController owner is used. */
    UPROPERTY(EditAnywhere, Category="Parameter")
    TObjectPtr<AAIController> Controller = nullptr;

    /** Optional moving target; when provided this overrides Destination. */
    UPROPERTY(EditAnywhere, Category="Parameter")
    TObjectPtr<AActor> TargetActor = nullptr;

    UPROPERTY(EditAnywhere, Category="Parameter")
    FVector Destination = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, Category="Parameter")
    FVector SphereCenter = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, Category="Parameter", meta=(ClampMin="100.0"))
    float SurfaceRadius = 1000.0f;

    UPROPERTY(EditAnywhere, Category="Parameter")
    FOrbitSphericalNavigationSettings NavigationSettings;

    /** A StateTree task may abort only the request it started. */
    UPROPERTY(Transient)
    int32 OwnedRequestId = 0;

    UPROPERTY(Transient)
    TWeakObjectPtr<UOrbitAIPathFollowerComponent> OwnedFollower;

    /** Keep possession identity separate from editable Controller parameter bindings. */
    UPROPERTY(Transient)
    TWeakObjectPtr<AAIController> OwnedController;

    UPROPERTY(Transient)
    TWeakObjectPtr<APawn> OwnedPawn;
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

    /** A compiled task remains valid only while the original controller still owns its pawn/follower. */
    static bool IsExecutionOwnerCurrent(AAIController* Controller, const APawn* Pawn,
        const UOrbitAIPathFollowerComponent* Follower);

    /** Pure request ownership/status translation, exposed for native verification. */
    static EStateTreeRunStatus EvaluateRequest(const UOrbitAIPathFollowerComponent* Follower, int32 RequestId);
};
