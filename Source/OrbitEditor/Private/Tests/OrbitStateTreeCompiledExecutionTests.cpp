#include "Misc/AutomationTest.h"
#if WITH_DEV_AUTOMATION_TESTS

#include "OrbitAIPathFollowerComponent.h"
#include "OrbitStateTreeMoveToTask.h"

#include "Tests/AutomationCommon.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"

#include "StateTree.h"
#include "StateTreeEditorData.h"
#include "StateTreeState.h"
#include "StateTreeCompiler.h"
#include "StateTreeCompilerLog.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeInstanceData.h"
#include "PropertyBindingPath.h"
#include "StructUtils/PropertyBag.h"
#include "Components/StateTreeAIComponentSchema.h"
#include "UObject/UnrealType.h"

/**
 * These fixtures deliberately compile an actual transient UStateTree and execute
 * it through the native FStateTreeExecutionContext. Unlike task schema tests,
 * neither the compiler nor the runtime StateTree state machine is simulated.
 * No project assets, maps or engine modifications are required.
 */
namespace OrbitCompiledStateTree
{
    struct FFixture
    {
        FTestWorldWrapper WorldWrapper;
        UWorld* World = nullptr;
        AAIController* Controller = nullptr;
        ACharacter* Character = nullptr;
        UCharacterMovementComponent* Movement = nullptr;
        UOrbitAIPathFollowerComponent* Follower = nullptr;
        UStateTree* Tree = nullptr;
        FStateTreeInstanceData TreeInstance;
        TUniquePtr<FStateTreeExecutionContext> Context;
        FString LastFixtureError;
        FInstancedPropertyBag TargetParameters;
        bool bUsesTargetBinding = false;

        bool Fail(const TCHAR* Message)
        {
            LastFixtureError = Message;
            return false;
        }

        bool CreateWorld()
        {
            if (!WorldWrapper.CreateTestWorld(EWorldType::Game)) return false;
            World = WorldWrapper.GetTestWorld();
            if (!World) return false;
            AActor* Planet = World->SpawnActor<AActor>();
            if (!Planet) return false;
            USphereComponent* Sphere = NewObject<USphereComponent>(Planet);
            Planet->AddInstanceComponent(Sphere);
            Planet->SetRootComponent(Sphere);
            Sphere->InitSphereRadius(1000.0f);
            Sphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
            Sphere->SetCollisionResponseToAllChannels(ECR_Block);
            Sphere->RegisterComponent();
            Character = World->SpawnActor<ACharacter>();
            if (!Character) return false;
            Movement = Character->GetCharacterMovement();
            if (!Movement) return false;
            Movement->bRunPhysicsWithNoController = true;
            Movement->MaxWalkSpeed = 240.0f;
            Movement->MaxAcceleration = 1500.0f;
            Movement->BrakingDecelerationWalking = 1400.0f;
            const FVector InitialUp = FVector::ForwardVector;
            Character->SetActorRotation(FQuat::FindBetweenNormals(FVector::UpVector, InitialUp));
            Character->SetActorLocation(FVector(1000.0f + Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 2.0f, 0, 0),
                false, nullptr, ETeleportType::TeleportPhysics);
            Movement->SetGravityDirection(-InitialUp);
            Movement->SetMovementMode(MOVE_Walking);
            Follower = NewObject<UOrbitAIPathFollowerComponent>(Character);
            Character->AddInstanceComponent(Follower);
            Follower->RegisterComponent();
            Follower->AcceptanceRadius = 60.0f;
            Follower->bRequireGrounded = true;
            Controller = World->SpawnActor<AAIController>();
            if (!Controller) return false;
            Controller->Possess(Character);
            return Controller->GetPawn() == Character;
        }

        bool CompileTree(const FVector& Destination, float Radius = 1000.0f, AActor* Target = nullptr)
        {
            // EditorData is owned by UStateTree. Set its reflected UObject slot
            // rather than relying on its visibility across engine versions.
            Tree = NewObject<UStateTree>(GetTransientPackage());
            if (!Tree) return Fail(TEXT("Cannot allocate transient native StateTree"));
            UStateTreeEditorData* EditorData = NewObject<UStateTreeEditorData>(Tree);
            if (!EditorData) return Fail(TEXT("Cannot allocate native StateTree editor data"));
            FObjectPropertyBase* EditorProperty = FindFProperty<FObjectPropertyBase>(UStateTree::StaticClass(), TEXT("EditorData"));
            if (!EditorProperty) return Fail(TEXT("Native StateTree EditorData reflection property missing"));
            EditorProperty->SetObjectPropertyValue_InContainer(Tree, EditorData);
            EditorData->Schema = NewObject<UStateTreeAIComponentSchema>(EditorData);
            UStateTreeState& Root = EditorData->AddRootState();
            UStateTreeState& Move = Root.AddChildState(TEXT("Orbit Move"), EStateTreeStateType::State);
            auto& TaskNode = Move.AddTask<FOrbitStateTreeMoveToTask>();
            FOrbitStateTreeMoveToInstanceData* Defaults = TaskNode.Instance.GetMutablePtr<FOrbitStateTreeMoveToInstanceData>();
            if (!Defaults) return Fail(TEXT("Orbit StateTree task has no typed instance data"));
            // Deliberately leave Controller unbound. Orbit resolves the native
            // AIController from the StateTree execution owner.
            Defaults->Destination = Destination;
            // Level actors must never be embedded in StateTree asset defaults.
            // For target-tracking tests, author a real StateTree parameter binding,
            // then pass the live actor as a per-execution parameter after compilation.
            Defaults->TargetActor = nullptr;
            if (Target)
            {
                constexpr const TCHAR* TargetParameterName = TEXT("OrbitTestTarget");
                FInstancedPropertyBag& RootParameters = const_cast<FInstancedPropertyBag&>(
                    EditorData->GetRootParametersPropertyBag());
                RootParameters.AddProperty(FName(TargetParameterName), EPropertyBagPropertyType::Object,
                    AActor::StaticClass());
                EditorData->AddPropertyBinding(
                    FPropertyBindingPath(EditorData->GetRootParametersGuid(), FName(TargetParameterName)),
                    FPropertyBindingPath(TaskNode.ID, GET_MEMBER_NAME_CHECKED(FOrbitStateTreeMoveToInstanceData, TargetActor)));
                bUsesTargetBinding = true;
                TargetParameters = RootParameters;
                if (TargetParameters.SetValueObject(FName(TargetParameterName), Target) != EPropertyBagResult::Success)
                {
                    return Fail(TEXT("Cannot assign runtime target to the StateTree global parameter bag"));
                }
            }
            Defaults->SphereCenter = FVector::ZeroVector;
            Defaults->SurfaceRadius = Radius;
            Defaults->NavigationSettings.LongitudeSamples = 24;
            Defaults->NavigationSettings.LatitudeSamples = 13;
            Move.AddTransition(EStateTreeTransitionTrigger::OnStateSucceeded, EStateTreeTransitionType::Succeeded, nullptr);
            Move.AddTransition(EStateTreeTransitionTrigger::OnStateFailed, EStateTreeTransitionType::Failed, nullptr);
            // This is a freshly authored transient StateTree, not a saved editor asset.
            // Compile it directly so compilation cannot be skipped by the asset
            // change-tracking manager. UE 5.8 exposes this API through StateTreeCompiler.h.
            FStateTreeCompilerLog CompilerLog;
            FStateTreeCompiler Compiler(CompilerLog);
            if (!Compiler.Compile(*Tree))
            {
                CompilerLog.DumpToLog(LogTemp);
                return Fail(TEXT("Native StateTree compiler rejected the authored Orbit task; inspect the StateTree compiler messages above"));
            }
            Context = MakeUnique<FStateTreeExecutionContext>(*Controller, *Tree, TreeInstance);
            // Native AI component schemas expose the controller in their context.
            // Populate reflected contexts without needing a bespoke Orbit schema.
            for (const FStateTreeExternalDataDesc& Desc : Context->GetContextDataDescs())
            {
                if (Desc.Struct && Desc.Struct->IsChildOf(AAIController::StaticClass()))
                {
                    Context->SetContextDataByName(Desc.Name, FStateTreeDataView(Controller));
                }
                else if (Desc.Struct && Desc.Struct->IsChildOf(AActor::StaticClass()))
                {
                    Context->SetContextDataByName(Desc.Name, FStateTreeDataView(Character));
                }
            }
            return (Context->IsValid() && Context->AreContextDataViewsValid())
                || Fail(TEXT("Compiled StateTree execution context/schema is invalid"));
        }

        EStateTreeRunStatus StartTree()
        {
            // UE 5.8: use the non-deprecated Start API, preserving the runtime
            // property-bag struct view only for tests that author a target binding.
            FStateTreeExecutionContext::FStartParameters StartParameters;
            StartParameters.InitialGlobalParameters = bUsesTargetBinding ? TargetParameters.GetValue() : FConstStructView();
            return Context->Start(StartParameters);
        }

        void Step(float DeltaTime = 1.0f / 60.0f)
        {
            const FVector Up = Character->GetActorLocation().GetSafeNormal();
            Movement->SetGravityDirection(-Up);
            Character->SetActorRotation(FQuat::FindBetweenNormals(FVector::UpVector, Up));
            Follower->TickComponent(DeltaTime, LEVELTICK_All, nullptr);
            Movement->TickComponent(DeltaTime, LEVELTICK_All, nullptr);
        }
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeArrival,
    "Orbit.AI.Native.CompiledStateTree.PhysicsSteppedArrivalAndSuccessTransition",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeArrival::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Build physical planet and possessed Character"), F.CreateWorld())) return false;
    const FVector Goal(1000.0f * FMath::Cos(PI / 5.0f), 1000.0f * FMath::Sin(PI / 5.0f), 0.0f);
    if (!F.CompileTree(Goal)) { AddError(F.LastFixtureError); return false; }
    EStateTreeRunStatus Status = F.Context->Start();
    if (!TestEqual(TEXT("Compiled tree started an Orbit movement request"), Status, EStateTreeRunStatus::Running)) return false;
    const int32 Id = F.Follower->MoveRequestId;
    if (!TestTrue(TEXT("Compiled StateTree owns a real Orbit request"), Id > 0 && F.Follower->bFollowingPath)) return false;
    for (int32 Frame = 0; Frame < 720 && Status == EStateTreeRunStatus::Running; ++Frame)
    {
        F.Step();
        Status = F.Context->Tick(1.0f / 60.0f);
    }
    TestEqual(TEXT("Engine StateTree success transition fires on physical arrival"), Status, EStateTreeRunStatus::Succeeded);
    TestEqual(TEXT("Actual follower reports arrival"), F.Follower->LastMoveResult, EOrbitAIMoveResult::Succeeded);
    TestEqual(TEXT("Arrival keeps the StateTree-owned request identity"), F.Follower->MoveRequestId, Id);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeInvalidDestination,
    "Orbit.AI.Native.CompiledStateTree.InvalidDestinationFailureTransition",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeInvalidDestination::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create isolated world"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector::ZeroVector, 0.0f)) { AddError(F.LastFixtureError); return false; }
    EStateTreeRunStatus Status = F.Context->Start();
    if (Status == EStateTreeRunStatus::Running) Status = F.Context->Tick(1.0f / 60.0f);
    TestEqual(TEXT("Engine StateTree failure transition fires when Orbit cannot start"), Status, EStateTreeRunStatus::Failed);
    TestFalse(TEXT("Invalid task did not start movement"), F.Follower->bFollowingPath);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeReplacement,
    "Orbit.AI.Native.CompiledStateTree.ReplacementCannotAbortNewOwner",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeReplacement::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create planet Character and AI Controller"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("Compiled tree starts running"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    const int32 OldId = F.Follower->MoveRequestId;
    FOrbitSphericalNavigationSettings Settings;
    Settings.LongitudeSamples = 24;
    Settings.LatitudeSamples = 13;
    const FVector NewGoal(1000.0f * FMath::Cos(0.85f), 1000.0f * FMath::Sin(0.85f), 0.0f);
    if (!TestTrue(TEXT("Independent Blueprint/behavior starts replacement request"),
        F.Follower->FollowSphericalSurfacePath(NewGoal, FVector::ZeroVector, 1000.0f, Settings))) return false;
    const int32 NewId = F.Follower->MoveRequestId;
    if (!TestTrue(TEXT("Replacement owns distinct identity"), NewId > OldId)) return false;
    EStateTreeRunStatus Status = F.Context->Tick(1.0f / 60.0f);
    if (Status == EStateTreeRunStatus::Running) Status = F.Context->Tick(1.0f / 60.0f);
    TestEqual(TEXT("Superseded compiled tree transitions to failure"), Status, EStateTreeRunStatus::Failed);
    TestEqual(TEXT("Exited StateTree does not cancel new owner"), F.Follower->MoveRequestId, NewId);
    TestTrue(TEXT("Newer navigation continues"), F.Follower->bFollowingPath);
    return true;
}


IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeStopAndRestart,
    "Orbit.AI.Native.CompiledStateTree.StopAbortsOnlyOwnedRequestAndRestart",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeStopAndRestart::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create isolated Character and planet"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("First execution started"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    const int32 FirstId = F.Follower->MoveRequestId;
    F.Context->Stop(EStateTreeRunStatus::Stopped);
    TestFalse(TEXT("Stopping compiled StateTree aborts its active request"), F.Follower->bFollowingPath);
    TestTrue(TEXT("Stopped instance retains request identity"), F.Follower->MoveRequestId == FirstId);

    if (!TestEqual(TEXT("Compiled StateTree can restart after stop"),
        F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    TestTrue(TEXT("Restart creates a new request identity"), F.Follower->MoveRequestId > FirstId);
    TestTrue(TEXT("Restart owns active movement"), F.Follower->bFollowingPath);
    F.Context->Stop(EStateTreeRunStatus::Stopped);
    TestFalse(TEXT("Final stop cleans up the active movement"), F.Follower->bFollowingPath);
    return true;
}


/** A generic AIController must not leave an owned move running after unpossession. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeUnpossess,
    "Orbit.AI.Native.CompiledStateTree.UnpossessCancelsOwnedMove",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeUnpossess::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create possessed Character"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("StateTree starts"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    const int32 OwnedId = F.Follower->MoveRequestId;
    F.Controller->UnPossess();
    TestNull(TEXT("Controller is genuinely unpossessed"), F.Controller->GetPawn());
    EStateTreeRunStatus Status = F.Context->Tick(1.0f / 60.0f);
    if (Status == EStateTreeRunStatus::Running) Status = F.Context->Tick(1.0f / 60.0f);
    TestEqual(TEXT("Compiled failure transition executes after loss of possession"), Status, EStateTreeRunStatus::Failed);
    TestFalse(TEXT("Former pawn's owned movement is cancelled"), F.Follower->bFollowingPath);
    TestEqual(TEXT("Cancellation preserves request identity"), F.Follower->MoveRequestId, OwnedId);
    return true;
}

/** Possession switch invalidates the old task without cancelling the new pawn's unrelated request. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreePossessionSwitch,
    "Orbit.AI.Native.CompiledStateTree.PossessionSwitchRejectsStaleFollower",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreePossessionSwitch::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create possessed Character"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("StateTree starts"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    ACharacter* OtherPawn = F.World->SpawnActor<ACharacter>();
    if (!TestNotNull(TEXT("Replacement pawn spawned"), OtherPawn)) return false;
    F.Controller->Possess(OtherPawn);
    TestTrue(TEXT("Controller switched pawns"), F.Controller->GetPawn() == OtherPawn);
    EStateTreeRunStatus Status = F.Context->Tick(1.0f / 60.0f);
    if (Status == EStateTreeRunStatus::Running) Status = F.Context->Tick(1.0f / 60.0f);
    TestEqual(TEXT("Original StateTree fails after possession switch"), Status, EStateTreeRunStatus::Failed);
    TestFalse(TEXT("Old owned follower is stopped"), F.Follower->bFollowingPath);
    TestFalse(TEXT("New pawn has no Orbit path follower"),
        FOrbitStateTreeMoveToTask::IsExecutionOwnerCurrent(F.Controller, F.Character, F.Follower));
    return true;
}

/** If another system has already replaced the request, stale StateTree teardown must leave it running. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeUnpossessReplacement,
    "Orbit.AI.Native.CompiledStateTree.UnpossessDoesNotCancelReplacement",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeUnpossessReplacement::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create possessed Character"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("StateTree starts"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    const int32 OldId = F.Follower->MoveRequestId;
    FOrbitSphericalNavigationSettings Settings;
    Settings.LongitudeSamples = 24;
    Settings.LatitudeSamples = 13;
    if (!TestTrue(TEXT("Second system replaces move"), F.Follower->FollowSphericalSurfacePath(
        FVector(1000.0f * FMath::Cos(0.85f), 1000.0f * FMath::Sin(0.85f), 0.0f),
        FVector::ZeroVector, 1000.0f, Settings))) return false;
    const int32 NewId = F.Follower->MoveRequestId;
    if (!TestTrue(TEXT("Replacement ID changed"), NewId > OldId)) return false;
    F.Controller->UnPossess();
    EStateTreeRunStatus Status = F.Context->Tick(1.0f / 60.0f);
    if (Status == EStateTreeRunStatus::Running) Status = F.Context->Tick(1.0f / 60.0f);
    TestEqual(TEXT("Stale StateTree fails"), Status, EStateTreeRunStatus::Failed);
    TestTrue(TEXT("Replacement move remains active"), F.Follower->bFollowingPath);
    TestEqual(TEXT("Replacement identity was not cancelled"), F.Follower->MoveRequestId, NewId);
    F.Follower->StopFollowing();
    return true;
}

/** The same compiled asset must safely reacquire the controller and a new request on restart. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeRepossessRestart,
    "Orbit.AI.Native.CompiledStateTree.RepossessRestartReacquiresOwnership",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeRepossessRestart::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create possessed Character"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("First run starts"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
    const int32 FirstId = F.Follower->MoveRequestId;
    F.Controller->UnPossess();
    F.Context->Stop(EStateTreeRunStatus::Stopped);
    TestFalse(TEXT("First run cancelled"), F.Follower->bFollowingPath);
    F.Controller->Possess(F.Character);
    TestTrue(TEXT("Original pawn repossessed"), F.Controller->GetPawn() == F.Character);
    TestEqual(TEXT("Restarted compiled tree runs"), F.Context->Start(), EStateTreeRunStatus::Running);
    TestTrue(TEXT("Restart creates a fresh request ID"), F.Follower->MoveRequestId > FirstId);
    TestTrue(TEXT("New request still moving"), F.Follower->bFollowingPath);
    F.Context->Stop(EStateTreeRunStatus::Stopped);
    TestFalse(TEXT("Restart cleanup stops owned move"), F.Follower->bFollowingPath);
    return true;
}


/** An Actor-targeted compiled task must fail when its target disappears mid-chase. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeTargetLoss,
    "Orbit.AI.Native.CompiledStateTree.DestroyedTargetFailsWithoutStaleMove",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeTargetLoss::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create planet and controller"), F.CreateWorld())) return false;
    AActor* Target = F.World->SpawnActor<AActor>();
    if (!TestNotNull(TEXT("Target actor spawned"), Target)) return false;
    Target->SetActorLocation(FVector(809.0169f, 587.7853f, 0.0f));
    if (!F.CompileTree(FVector::ZeroVector, 1000.0f, Target)) { AddError(F.LastFixtureError); return false; }
    if (!TestEqual(TEXT("Actor chase compiled and started"), F.StartTree(), EStateTreeRunStatus::Running)) return false;
    const int32 StartedId = F.Follower->MoveRequestId;
    Target->Destroy();
    F.Step();
    EStateTreeRunStatus Status = F.Context->Tick(1.0f / 60.0f);
    if (Status == EStateTreeRunStatus::Running) Status = F.Context->Tick(1.0f / 60.0f);
    TestEqual(TEXT("Target loss fires compiled failure transition"), Status, EStateTreeRunStatus::Failed);
    TestFalse(TEXT("Destroyed-target follower stops"), F.Follower->bFollowingPath);
    TestEqual(TEXT("Target loss retains request identity"), F.Follower->MoveRequestId, StartedId);
    return true;
}

/** Repeated task cancellation must never reuse request IDs or strand movement. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOrbitCompiledStateTreeRepeatRestart,
    "Orbit.AI.Native.CompiledStateTree.RepeatedStopRestartIdentity",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOrbitCompiledStateTreeRepeatRestart::RunTest(const FString& Parameters)
{
    using namespace OrbitCompiledStateTree;
    FFixture F;
    if (!TestTrue(TEXT("Create planet and controller"), F.CreateWorld())) return false;
    if (!F.CompileTree(FVector(809.0169f, 587.7853f, 0.0f))) { AddError(F.LastFixtureError); return false; }
    int32 PreviousId = 0;
    for (int32 Iteration = 0; Iteration < 8; ++Iteration)
    {
        if (!TestEqual(TEXT("Compiled tree starts again"), F.Context->Start(), EStateTreeRunStatus::Running)) return false;
        const int32 CurrentId = F.Follower->MoveRequestId;
        if (!TestTrue(TEXT("Each start receives a unique newer request ID"), CurrentId > PreviousId)) return false;
        if (!TestTrue(TEXT("Task starts a real movement"), F.Follower->bFollowingPath)) return false;
        F.Context->Stop(EStateTreeRunStatus::Stopped);
        if (!TestFalse(TEXT("Stop aborts only the current task"), F.Follower->bFollowingPath)) return false;
        TestEqual(TEXT("Stop does not advance request identity"), F.Follower->MoveRequestId, CurrentId);
        PreviousId = CurrentId;
    }
    return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS

