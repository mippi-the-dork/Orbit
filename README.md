> **Current development build: Orbit 0.2.96 (Iteration 086).** Native compiled-StateTree execution regression fixtures cover arrival, failure, replacement-request safety and stop/restart. The native Orbit StateTree task now supports unbound AIController resolution and independently editable StateTree task parameters. UE 5.8.3 compilation and testing pending. See [Iteration 086](Docs/ITERATION_086.md).

> **Current development build: Orbit 0.2.68 (Iteration 071).** Fixes requesting-Character exclusion across spherical navigation graph edges and endpoint connectors; strengthens the capsule near-miss regression fixture. See [Iteration 071](Docs/ITERATION_071.md). UE 5.8.3 build and tests pending.

> **Current development build: Orbit 0.2.59 (Iteration 063).** Adds three solver-backed native automation tests using two real Chaos rigid bodies joined by a runtime physics constraint: gravity response, particle recreation, and source lifecycle. Runtime gravity implementation and Blueprint interfaces are unchanged. **This is not yet a skeletal Physics Asset automation fixture.** See [Iteration 063](Docs/ITERATION_063.md). UE 5.8.3 build and execution are not yet verified.

> **Orbit 0.2.50 (Iteration 056):** Gravity Source Actor and Gravity Source Component Details panels have aligned category names and explicit authoring order (Gravity, Affected Objects, Shape controls, Overlapping Fields, Vortex, Visualization, diagnostics). Added explanatory tooltips, conditional visibility for shape-specific tuning, and an editor metadata regression test. This pass makes **no runtime gravity or serialized value changes**; the previous 0.2.49 tangent direction behavior is preserved. See [Details Panel UX](Docs/DETAILS_PANEL_UX.md) and [Iteration 056](Docs/ITERATION_056.md). UE 5.8.3 editor compilation, packaging and visual validation remain pending.

> **Orbit 0.2.31 (Iteration 042):** Optional Chaos solver parity for receiver channel masks (including combinations) and both Vortex physics modes, with identity-keyed particle receiver snapshots and actual substep velocity for Spiral Capture. Two independent default-off project settings, five native policy tests and five new live-world tests. Previous 38 automated tests passed in user UE 5.8.3; the 10 new tests require UE validation. Standard remains the default. See [Iteration 042](Docs/ITERATION_042.md) and [Compatibility Parity](Docs/COMPATIBILITY_PARITY.md).

> **Orbit 0.2.29 (Iteration 040):** Compatibility parity work has begun. A new, **default-Off** Expanded Field Compatibility option extends the existing opt-in Chaos solver path to Axis, Spline, Volume, bounded Directional and mixed position-based fields, using the same authoring and Blueprint gravity APIs as Standard. Standard remains the default. Vortex, alternate channels and skeletal/compound rigid bodies retain Standard fallback. See [Compatibility Parity](Docs/COMPATIBILITY_PARITY.md), [Experimental Gravity](Docs/EXPERIMENTAL_GRAVITY.md), and [Iteration 040](Docs/ITERATION_040.md). New features need Windows UE 5.8.3 validation; the prior 22/22 automated-test and packaged-game success applied to Iteration 039.

> **Orbit 0.2.28 (Iteration 039):** Compatibility and performance-validation pass. The gravity integration remains unchanged; Standard remains the default and all experimental modes keep their existing opt-in behavior. Four new native automation tests, a standard-library Motion History analyzer, and separate Win64 Development/Shipping packaging checks are included. See [Iteration 039](Docs/ITERATION_039.md), [Experimental Gravity](Docs/EXPERIMENTAL_GRAVITY.md), [Performance Validation](Docs/PERFORMANCE_VALIDATION.md), and [Shipping Validation](Docs/SHIPPING_VALIDATION.md). **Windows build and game Shipping packaging for this iteration are not yet verified.**

# Orbit

**Orbit** is a C++ gravity field plugin for Unreal Engine 5.8.3. Designers can place gravity sources in a level to author spherical, cylindrical, directional, bounded-volume, and spline-shaped gravity. Gameplay code can query the same field, while an initial runtime subsystem automatically applies custom acceleration to eligible physics-simulating components.

**Current development version:** 0.2.87 (Iteration 078, demand-sampled spherical navigation, capsule profiling, native StateTree task, query helpers; UE verification pending)  
**Target:** Unreal Engine 5.8.0–5.8.3, Win64; 5.8.3 is the user-test target  
**Engine modifications:** None  
**Runtime behavior:** Standard default unchanged. Single Directional/Point, Multi-Point, Mixed Point + Directional and Early Ownership remain separately opt-in and retain their eligibility restrictions. User-validated experiments include natural sleeping and source movement in 5.8.3.  
**Current UE test baseline:** v0.2.86 passed 193/193 Orbit automation tests in UE 5.8.3. v0.2.87 changes are pending compile and testing. Full Unreal Insights / shipping verification remains separate.

Orbit is a *gravity framework*, not a replacement for Unreal AI or CharacterMovement. See [Native AI integration and limitations](Docs/AI_NATIVE_INTEGRATION.md). The world owns the gravity field. Physics, movement and future navigation/EQS integrations query the same definition.

## Iteration 039: compatibility, repeatable motion diagnostics, and packaging

No changes to gravity delivery, source blending, early ownership, damping, sleeping, or any existing Project Settings. Adds four native Automation Framework field-transition/eligibility tests (22 total), an offline standard-library CSV/ZIP Motion History analyzer (`Scripts/AnalyzeGravityMotion.py`), a performance comparison guide, and configurable Development/Shipping game packaging checks. The long timed source-movement tests show intermittent local speed increases consistent with changing gravity influence and later slowing; they do **not** establish an energy injection defect, and the plugin does not impose a "must eventually sleep" policy. See [`Docs/ITERATION_039.md`](Docs/ITERATION_039.md).

## Iteration 038: mixed Point + Directional experiment

Separately opt in to **Experimental: Mixed Point + Directional Sources** for eligible fields and Channel-0 static meshes. The user successfully ran all **18/18** automation tests and completed stationary two-planet PIE tests: all six spheres naturally slept with the experimental solver, versus none with Standard in one matched recording. Both Blended and Strongest Influence produced valid stationary results. Source-movement tests were later recorded; speed can vary with source positions, field ranges and motion, so don't equate being awake with a physics defect. See [`Docs/ITERATION_038.md`](Docs/ITERATION_038.md) and the maintained [`Docs/EXPERIMENTAL_GRAVITY.md`](Docs/EXPERIMENTAL_GRAVITY.md).

## Iteration 037: opt-in multiple Point gravity integration

**Standard remains the default**, and users already testing a single Directional or Point solver field are not automatically enrolled in multi-source experiments. Enable **Experimental Chaos Gravity (Directional + Point)** and separately enable **Experimental: Multiple Point Sources** (default **Off**) to evaluate 2–32 eligible ordinary Point sources together inside the Chaos physics step. Supported combinations include Additive, Override, priority, finite ranges and falloff on Channel 0 only. Mixed source shapes, nondefault source channels, unsupported receiver masks and other body types use Standard. Motion History adds a **125th** column `experimental_chaos_multi_point_gravity`. **Later user-tested in UE 5.8.3 PIE.** See [Experimental Gravity](Docs/EXPERIMENTAL_GRAVITY.md) and [Iteration 037](Docs/ITERATION_037.md).

## Iteration 036: optional pre-BeginPlay solver ownership

Under **Project Settings > Plugins > Orbit > Physics > Gravity Integration**, enable **Experimental Chaos Gravity (Directional + Point)**, and then explicitly enable **Experimental: Claim Gravity Before BeginPlay** (default **Off**) to attempt ownership before the first Actor `BeginPlay` and regular subsystem Tick. This experiment preclaims only eligible pre-existing simulated Static Mesh bodies inside an eligible field. It avoids an early external `AddForce` and does not change the project's World Gravity Z. Other fields, bodies, newly spawned actors and existing projects retain their existing behavior. **User-tested in a controlled six-sphere planet scene.** For setup, evidence and exact A/B instructions, see [`Docs/EXPERIMENTAL_GRAVITY.md`](Docs/EXPERIMENTAL_GRAVITY.md) and [`Docs/ITERATION_036.md`](Docs/ITERATION_036.md).

## Iteration 034: opt-in Chaos solver gravity for one uniform directional field

Under **Project Settings > Plugins > Orbit > Physics > Gravity Integration**, **Rigid Body Gravity Application** defaults to **Standard (Existing AddForce)** and changes no existing project's gravity. The opt-in **Experimental Chaos Gravity (Directional + Point)** option uses Chaos gravity group 7 for eligible static-mesh bodies with either one unlimited, constant-strength Directional field (user-validated in UE 5.8.3) or **one inward/outward Point field** (user-tested per-particle physics-step integration). No `AddForce` is submitted for eligible solver-owned bodies. Axis/Spline/Volume, vortex and group conflicts remain Standard; multiple ordinary Point sources require their own new default-off option. Separate Receiver diagnostic flags and append-only Motion History CSV columns identify which path is active. This is **not production-validated**. The maintained guide is [Experimental Gravity](Docs/EXPERIMENTAL_GRAVITY.md); see [Iteration 036](Docs/ITERATION_036.md) for the current test sequence. Rest Stabilization and Supported Damping are separate preexisting toggles; disable both for the controlled sleep A/B.

## Iteration 033: opt-in camera-relative facing for first-person Characters

`Orbit Character Controls` offers **Facing Mode** with **Movement Direction** (default, identical to the existing setup), **Camera Direction** (opt-in) and **Manual (External)**. Camera mode drives the Character's local gravity-tangent yaw toward the camera heading, **including at idle**, without making the capsule follow camera pitch. It uses **Camera Facing Response Rate = 0** (immediate yaw) by default; designers can choose a positive rate for smooth body turning. It works with Orbit's transported gravity camera frame or standard controller rotation when gravity camera orientation is disabled. At near-vertical look directions, heading is preserved rather than jumping to a world cardinal axis.

For first-person use: select `Orbit Character Controls` on your Character Blueprint, change **Facing Mode → Camera Direction**, keep **Disable Competing Native Rotation** on, and continue forwarding **IA_Move** and **IA_Look** through the existing Orbit input nodes. In a first-person Character without a Spring Arm, controller-driven camera rotation uses the existing fallback, including its documented world-Euler limitations at extreme planet orientations. Existing third-person assets and previously saved `Face Movement Direction` settings are unchanged; no physics, Mover, gravity-source, Animation Blueprint or input-binding behavior changes by default. See [`Docs/ITERATION_033.md`](Docs/ITERATION_033.md).

## Iteration 032: character standing-load isolation and gravity A/B diagnostics

- Character Gravity now selectively limits **Character Movement's extra standing force** while Walking on an Orbit-managed simulating base. Enabled by default, with `Orbit Standing Downward Force Scale = 0`. Authored Character Movement values are restored upon leaving the base/field or disabling the component. Native collision, push and bounce forces remain functional; this does not promise to eliminate penetration from other causes.
- Optional **Compare Native World Gravity on Matching Fields** (Project Settings > Orbit > Physics > Diagnostics) is OFF by default. Only world-down field accelerations matching WorldSettings gravity can use native Chaos gravity for a diagnostic flat-world A/B, never also Orbit AddForce. It is not a planet-wide gravity mode.
- Two native policy regression tests are added (33 tests in five targeted suites), CSV unchanged at 122 fields, and [`Iteration 032`](Docs/ITERATION_032.md) contains a real PIE character/cube 2x2 test matrix. A direct Chaos pre-integration backend remains future work pending evidence.

## Iteration 031: recoverable sleep suppression, sphere rest and bounded support caching

- A body with repeated immediate manual-sleep wakeups can recover after six continuously stable seconds and its cooldown, instead of remaining indefinitely suppressed. Recovery allows a single probationary sleep attempt; another immediate wake returns to the longer hold. Native Chaos sleeping and external wakes remain unaffected.
- Simple **sphere-only collision** uses a 1 cm continuous support-position envelope, while boxes, convex and compound shapes retain the conservative 0.25 cm default. The same low tangent/angular speed, stationary support, no-flight and solver-normal velocity gates still apply. Intended to address the measured sphere rest-timer resets.
- A confirmed sideways obstruction may be temporarily ignored by the *support query only* for up to 0.12 s. Motion, changed gravity, new support or cache expiry returns to the original unfiltered sweep. A failed cached query falls back to the original query and bounded retry. No actual physics collision is ignored.
- Motion History appends five columns to 117 existing fields (122 total). Four native Automation Framework tests cover stability recovery, simple sphere displacement, cache invalidation, and multi-frame policy sequence (19 Rest, 8 History, 4 Mover = 31 targeted tests). These are helper/policy tests, **not a real Chaos PIE integration test**. See [Iteration 031](Docs/ITERATION_031.md).

## Iteration 030: Chaos wake evidence and bounded rest retries

- Stop *Orbit manual sleep attempts* for the current stable-contact episode after two immediate reawakening failures (configurable); rearm only after sustained real movement or loss of support. Native Chaos sleeping, contact response, and gravity remain enabled. The earlier 2-second retry cooldown continues to apply before the limit is reached.
- Measure actual displacement across a continuous support episode. A body may qualify for manual rest despite small normal-direction solver velocity when it remains spatially stationary, has low tangential/angular motion, and is within the configured conservative normal-velocity limit. Real motion, bounce, or drifting resets the timer.
- When the short gravity-relative support sweep finds only a sideways blocking obstacle, allow at most one additional query (configurable 0–2) ignoring **only that rejected component**. Does not ignore real collisions, change Chaos contacts, or perform retries on successful support queries.
- Observe native `OnComponentWake` / `OnComponentSleep` when the simulated component has **Generate Wake Events** enabled. The plugin does not alter that physics setting. Unreal does not guarantee notifications for all wakes; sampled awake transitions and explicit Orbit field-change flags remain distinct. Optional `bLogNativeWakeEvents` prints observed events.
- CSV now has **117 columns**, preserving the first 105 from Iteration 029 and appending event counters, retry suppression, stable displacement, and secondary-sweep evidence. Added three new native Automation Framework tests (15 Rest + 8 Motion History + 4 Mover = 27 targeted). See [Iteration 030](Docs/ITERATION_030.md).

## Iteration 029: conservative rest stability and support selection

- After a manual sleep followed by an immediate non-field-change wake (within 0.15 s), pause further Orbit **manual sleep requests** for a configurable 2 seconds. Normal Chaos physics, collision, gravity and eligible supported damping continue.
- Require fresh support, a consistent supporting component, and stable body/support speeds for the full rest time before manual sleeping. Favor stationary support candidates over near-equivalent moving candidates during the **existing** near-contact sweep; preserve normal-alignment acceptance and legitimate slopes/stacking.
- Fast-moving simulated supports are no longer eligible as stationary anchors for Orbit's artificial sleep or temporary native supported damping. Static geometry and slow stacked bodies work as before. The new settings are under **Project Settings > Plugins > Orbit > Physics > Rest**.
- For capture from near PIE startup, set `Orbit.Motion.AutoStartAll 1` in the Editor console before PIE; optionally change `Orbit.Motion.AutoDuration 20` / `Orbit.Motion.AutoRate 60`. Restore `Orbit.Motion.AutoStartAll 0` when finished. CSV expands from 95 to **105 fields**, appending support motion and sleep-retry evidence; previous fields are unchanged.
- Five additional pure Automation Framework tests (8 Motion History, 12 Rest, 4 Mover); runtime PIE/contact behavior still needs verification. See [Iteration 029](Docs/ITERATION_029.md).

## Iteration 028: measured support evidence and truthful sleep-state diagnostics

- Captured `tangential_speed` and `angular_speed` now come from **current Chaos velocity**, including sleeping bodies. Runtime receiver diagnostics are also refreshed on the sleeping path; no cached awake speed is presented as current motion.
- Extend the **existing** support query's evidence with blocking-hit and rejected-normal counts, best rejected candidate/component geometry, probe skip reason, actual native damping values and configured Orbit rest/damping parameters. **No extra collision queries** and no changes to support thresholds, gravity, force, damping, or sleep decisions.
- The interleaved CSV retains all prior 53 columns and appends 42 new fields (95 columns total), including capture-start PIE time, per-body starting state, first *observed* fresh support/sleep transitions, support changes and query outcomes. Timestamps and transitions are game-tick observations, not Chaos contact events.
- Three independent UE Automation Framework tests authored for current velocity, query-outcome classification and sampled transitions (59 core + 4 Mover tests total). UE 5.8.3 build and PIE export remain to be verified.
- See [Physics Motion History](Docs/PHYSICS_MOTION_HISTORY.md) and [Iteration 028](Docs/ITERATION_028.md).

## Iteration 027: all-body motion history for complex scenes

- Record every currently Orbit-managed simulated primitive in one PIE session with `Orbit.Motion.StartAll [seconds=20] [Hz=60]`, without selecting autogenerated internal Actor names. Existing `Orbit.Motion.Start <name>` remains supported.
- Use a fixed session roster, independent sample/reversal histories, stable per-body identifiers, and a single combined CSV with Actor labels and Static Mesh asset paths. Hard bounds: 256 bodies and 250,000 total rows. Export streams UTF-8 batches to avoid allocating a second full CSV in RAM.
- Recorder does not modify any gravity, collision, damping or sleep behavior; it remains game-thread instrumentation, not a Chaos substep recorder. Two additional automation tests authored (56 core + 4 Mover); this iteration's UE build/PIE tests are still pending.
- See [Physics Motion History](Docs/PHYSICS_MOTION_HISTORY.md) and [Iteration 027](Docs/ITERATION_027.md).

## Iteration 026: targeted motion-history capture for curved-surface physics

- Adds **non-invasive, bounded, one-body motion recording** during PIE. It records transforms, center of mass, linear/angular velocities, the selected gravity source, existing support-query results, contact-geometry metadata, damping/awake state and tangential direction reversals.
- Use `Orbit.Motion.List`, `Orbit.Motion.Start <name> [seconds] [Hz]`, `Orbit.Motion.Status`, `Orbit.Motion.Stop` and `Orbit.Motion.Export [label]`. CSV exports go to `Project/Saved/Orbit/MotionHistory`. On PIE shutdown, Orbit attempts to save unexported captured data automatically.
- Supports controlled comparisons of **Damp Supported Rigid Body Motion** off/on for cube and sphere bodies resting on planets. Captures only the game-thread perspective; not Chaos substeps or solver manifolds. Recording does not modify the physics behavior introduced in Iteration 025.
- Three additional automation tests authored (54 core + 4 Mover tests). Compilation and PIЕ tests in UE 5.8.3 pending.
- See [Physics Motion History](Docs/PHYSICS_MOTION_HISTORY.md) and [Iteration 026](Docs/ITERATION_026.md).

## Iteration 025: native contact damping and reliable diagnostics

- Replaced intermittent game-thread supported-body `AddForce` / `AddTorque` corrections with **native Chaos linear and angular damping**, applied only during detected gentle support and restored to the component's original values on support loss or Orbit release. No additional rest forces are injected.
- Existing **Supported Linear Damping** setting now controls native **linear damping** during supported contact (all velocity axes); it does not project only onto a surface tangent. The old property identifier is retained for project configuration compatibility.
- Added read-only **Last Physics Body Diagnostics** to the optional **Orbit Gravity Receiver** component and **Get Physics Body Diagnostics** on the Orbit World Subsystem for individual simulated primitives. This exposes source radial alignment, support normal, approximate source/geometry center offset, native gravity and native damping state, without relying on floating debug text.
- Updated viewport debug string duration; no guarantee of per-frame text visibility across PIE modes. Correct radial field behavior plus repeated equator settling still requires collision/physical-material/substep investigation. See [Iteration 025](Docs/ITERATION_025.md).

## Iteration 024: spherical physics diagnostics

- Physics gravity for simulated components samples the **rigid-body center of mass** rather than an imported mesh's Actor/Component pivot.
- Added a bounded contact-grace window to reduce rest damping flicker from short collision-query misses. The debug visualization now distinguishes verified contact (cyan), grace (blue), unsupported (amber), and surface/field normal mismatch (red).
- Physics Rest debug displays the Point source's radial alignment and difference from the supporting sphere's bounds center. This helps diagnose spheres drifting toward a preferred equator, which **is not an expected property of Point/Inward gravity**. Do not raise damping to conceal a source offset or conflicting field. [Iteration 024](Docs/ITERATION_024.md) details the isolation test.
- Does not change characters, animation, Mover, or the gravity-field evaluator. Runtime Chaos testing is still required.

## Iteration 023: supported rigid-body rest and rolling

- Added optional **contact-only** tangential and angular damping to help simulated spheres stop rolling and cubes stop slowly spinning on Point/Inward planets and curved Axis fields. The default rates are 1.5 /s (tangent) and 2.0 /s (angular) under **Project Settings > Plugins > Orbit > Physics > Rest**.
- Changed support detection from a bounding-sphere center ray to a short sweep of the actual static-mesh collision geometry, accepting only upward supporting normals. Fast gravity-normal impacts and unsupported/free-flying bodies are excluded from damping.
- Preserved the original slow supported-body sleep gate and component opt-outs (`Orbit.NoRest`, `Orbit.Ignore`). Added optional cyan/amber support debug lines. No Character, Mover, or animation functional changes.
- Added three physics-rest math tests (47 core + 4 internal Mover tests authored); requires UE 5.8.3 build and PIE physics verification.

See [Iteration 023](Docs/ITERATION_023.md) and [Components & Blueprint API](Docs/COMPONENTS_AND_BLUEPRINT_API.md).

## Iteration 022: Verified gravity-relative animation and jump state

- The user verified that `Get Orbit Gravity Animation State` fixed **semi-strafing while running** by replacing their AnimBP's world-XY `Vector Length XY` (GroundSpeed) and `Calculate Direction` (Direction) values. The supplied `ABP_Unarmed_Orbit` and `BS_Idle_Walk_Run` state-machine/Blend Space graph are transcribed into a complete setup example in [Docs/Examples/ABP_UNARMED_ORBIT_VERIFIED_WORKFLOW.md](Docs/Examples/ABP_UNARMED_ORBIT_VERIFIED_WORKFLOW.md).
- Animation State now exposes **Gravity Relative Vertical Speed**, **Is Ascending** and **Is Descending** so Jump/Fall transitions can use local Up rather than `Velocity.Z`.
- New pure **Calculate Orbit Gravity Vertical Speed** node works from any valid velocity and gravity Up.
- Optional **Orbit Gravity Anim Instance** native parent caches animation state on the game thread. No native `.uasset` graphs are shipped or rewritten; users still need to connect the correct data to their Blend Spaces.
- Added three math/default-value automation tests: 44 authored core tests plus 4 internal Mover tests. Source-only, not UE 5.8.3 build verified.


## Iteration 021: Facing activation and shape-aware Volume Max Distance

- Fixed the v0.2.9 facing gate observed in PIE: `Orbit Character Controls` could tick and receive hundreds of movement events while `IsActive()` was false. New components default to Auto Activate, and an inactive saved Blueprint instance is activated at BeginPlay when Face Movement Direction is enabled. Explicit runtime `Deactivate()` after startup still disables facing ownership.
- Added `Facing Begin Play Activation Count` diagnostic to confirm an inactive Blueprint component was repaired. The cyan desired-facing and yellow actual-facing arrows should now update if the movement path is healthy.
- Volume finite Max Distance now caps **the selected shape's local size**, rather than imposing a second spherical influence mask. Editor blue Max Distance bounds, gravity evaluation, previews and Linear falloff all use the effective Box/Sphere/Cylinder/Capsule dimensions. Non-Volume source metrics are unchanged.
- Added `Orbit.Character.ControlsAutoActivationDefault` and `Orbit.Field.VolumeMaxDistanceRespectsShape` automation regressions. **41 authored core tests + 4 Mover tests** (UE build/PIE not yet verified).
- See [Iteration 021](Docs/ITERATION_021.md), [Animation Integration](Docs/ANIMATION_INTEGRATION.md) and [Gravity Source Actor](Docs/GRAVITY_SOURCE_ACTOR.md).

## Iteration 020: Character-facing rotation applied after native movement

- Fix the v0.2.8 behavior where requested/actual movement arrows tracked correctly on spheres but the Character's actual Actor Forward remained fixed. Final facing is applied on every eligible post-movement Controls tick, not conditionally skipped when native movement callbacks fire.
- Add cyan desired-facing debug arrow, leave yellow for actual Actor Forward, and expose precise rotation attempt/success/error/drift counters in PIE.
- Restore/reassert native rotation ownership flags, allow locally controlled and authoritative Characters, and retain the one-plugin Orbit/OrbitEditor/OrbitMover structure.
- Three new mathematical facing tests (39 base Orbit + 4 internal Mover authored). See [Iteration 020](Docs/ITERATION_020.md), [Animation Integration](Docs/ANIMATION_INTEGRATION.md) and [Components and Blueprint API](Docs/COMPONENTS_AND_BLUEPRINT_API.md).
- This source release is **not UE 5.8.3 compiled or PIE verified**. Animation Blueprint wiring remains necessary to repair world-XY or world-up warping in existing Manny/Quinn graphs.

## Iteration 018: Character facing and gravity-relative animation bridge

- **One character-rotation owner:** when `Orbit Character Controls` owns locally controlled movement facing, `Orbit Character Gravity` stops independently rotating that Actor. Gravity still drives the native gravity direction and magnitude pre-movement; Controls applies ONE aligned Up + tangent Forward pose on native Character Movement's completed-movement delegate. Without Orbit Controls owning facing, Gravity retains its independent alignment behavior.
- **Stable idle heading:** the Controls facing frame parallel-transports across curved terrain, including equators and poles, rather than extracting world yaw or stopping Up alignment when movement input ends.
- **Native rotation conflict prevention:** when enabled (default), Orbit Controls temporarily disables Character Movement `Orient Rotation to Movement`, `Use Controller Desired Rotation`, and the Character's `Use Controller Rotation Yaw` while owning orientation. It restores the previous values on release/end play. This does **not** disable rotation from third-party systems.
- **Animation Blueprint data:** new `Get Orbit Gravity Animation State` pure Blueprint node returns gravity-tangent Ground Speed, signed relative direction, forward/side speed, acceleration, Should Move, Falling, gravity Up/Down, floor normal and world-space tangent movement heading. The older `Get Gravity Relative Locomotion` remains available.
- **Locomotion debug:** opt-in arrows for gravitational Up (white), input intent (blue), actual tangent velocity (green), and actor forward (yellow); angle/speed diagnostics in component Details.
- **Important:** Existing Manny/Quinn Animation Blueprints are **NOT automatically rewritten**. If they still use world XY `Vector Length XY` or world-yaw movement direction, the visible semi-strafe can remain. Apply the graph wiring described in [Animation Integration](Docs/ANIMATION_INTEGRATION.md). Also inspect orientation warping and stride warping if the gait still changes with consistent gravity-relative inputs.
- **Testing:** four new math regressions for forward-running invariance across all 6 cardinal Up directions, lateral/backward direction, full sphere heading transport, and opposing Up. No UE runtime tests were run in this environment.

See [Iteration 018](Docs/ITERATION_018.md), [Animation Integration](Docs/ANIMATION_INTEGRATION.md) and [Components and Blueprint API](Docs/COMPONENTS_AND_BLUEPRINT_API.md).

## Iteration 017: one Orbit plugin, internal optional Mover module

- **Only one installable plugin:** `Orbit/Orbit.uplugin`. The adapter lives at `Orbit/Source/OrbitMover/` alongside `Orbit` and `OrbitEditor`. No separate OrbitMover plugin descriptor exists.
- **Mover stays optional:** the internal `OrbitMover` module depends only on Core, CoreUObject, Engine and Orbit. It discovers an active Epic Mover component at runtime and calls its reflected `SetGravityOverride` / `SetUpDirectionOverride` functions. Orbit itself can build and load when Epic Mover is disabled.
- **Known timing limitation:** the optional adapter uses a pre-physics game-thread tick and, where possible, a tick prerequisite on Mover. This is NOT the same as subscribing to Mover's typed pre-simulation callback. It is an experimental synchronous kinematic integration, not guaranteed correct for independent simulation or network prediction; Chaos/async remains unsupported.
- **No migration layer:** this is a source-development consolidation with no public installs to preserve. Remove any old project `Plugins/OrbitMover/` directory if present; install only `Plugins/Orbit/`.

See [Iteration 017](Docs/ITERATION_017.md) and [Mover integration](Docs/MOVER_INTEGRATION.md) for detailed scope and testing.

## Iteration 016: source arbitration and reusable components

- **Override Resolution** (Project Settings > Plugins > Orbit): Priority Override (legacy), Strongest Influence (default), Blended Influence. Explicit highest Priority always wins. Equal-priority competition scores current acceleration and normalized source distance, including Constant falloff.
- **Character source hysteresis** and **gravity direction smoothing**: configurable in Orbit Character Gravity. They stabilize winner changes and orient gradually; they do not change physical gravity acceleration.
- **Orbit Gravity Source Component**: put any of the five field types directly onto an Actor, including native spline sourcing, channels and vortex settings. Embedded sources share the same subsystem/physics/Blueprint gravity field as dedicated source actors.
- **Orbit Gravity Orientation Component**: continuously align any signed local axis toward local gravity Up. Auto combined-field sampling or opt into a specific source actor/component. Do not combine with another system rotating the same actor.
- **Blueprint orientation helpers**: Get Orbit Gravity Up for Actor, Make Orbit Axis Aligned Rotation, Orient Actor to Orbit Gravity.

These are experimental source changes, **not** a claim of a successful UE 5.8.3 build. Complete usage details: [Iteration 016](Docs/ITERATION_016.md), [Components & Blueprint API](Docs/COMPONENTS_AND_BLUEPRINT_API.md), [Gravity Sources](Docs/GRAVITY_SOURCE_ACTOR.md), [Mover Integration](Docs/MOVER_INTEGRATION.md).

## What is included

| Capability | Status |
| --- | --- |
| Point (planet, spherical interior) | Implemented in field evaluator; pending UE test |
| Axis (cylindrical or Halo-style radial gravity) | Implemented; pending UE test |
| Directional (uniform field, reversed gravity) | Implemented; pending UE test |
| Volume (rotated Box, Sphere, Cylinder, Capsule) | Implemented; pending UE test |
| Editable spline (curved and closed tubular worlds) | Implemented, sampled as polyline; pending UE test |
| Inward and outward fields, plus signed radial vortex modes | Implemented for Point, Axis and Spline; pending UE test |
| Velocity-aware inward vortex spiral capture for rigid bodies | Implemented as configurable alternative to continuous tangential force; pending UE test |
| Inverse-square, linear and constant strength | Implemented; pending UE test |
| Bounded influence and rotated box masks | Implemented; pending UE test |
| Priority overrides and additive combinations | Implemented; pending UE test |
| Zero-gravity field and null-direction detection | Implemented; pending UE test |
| Runtime world subsystem and Blueprint queries | Implemented; pending UE test |
| Automatic ordinary simulated rigid-body gravity | **Experimental** game-thread `AddForce` bridge |
| Gravity-enabled-state preservation and opt-out tags | Implemented; pending UE test |
| Optional Character Movement direction/strength bridge, native-gravity restoration and opt-in actor alignment | **Experimental**, supports tested-source path with UE PIE validation pending |
| Post-movement native FindFloor landing assist, live PIE property mirroring and runtime Strength diagnostics | **Experimental**; subject to UE floor sweep and landing validation |
| Optional gravity-relative input, actual-velocity facing and quaternion Spring Arm camera (native Character Movement) | **Experimental**; manual Enhanced Input Blueprint hookup required |
| Gravity-relative animation locomotion + animation state query (speed, acceleration, direction, falling), stable heading transport and single character-rotation owner | Implemented in source; existing Animation Blueprint must be rewired |
| Gravity-frame creation and relative/world transform conversion Blueprint nodes | Implemented; pending UE test |
| Editor volumetric field arrows and purple streamlines, relative density (1–10), influence wireframes | Implemented; pending UE test |
| Actor viewport billboard from supplied Orbit artwork | Implemented with Editor-only transient texture; pending UE visual test |
| Orbit editor icons | Registered for plugin browser, gravity-source actor, character gravity component and class thumbnail; pending UE visual test |
| Field math and Mover policy automated tests | 39 base Orbit field/character tests plus 4 internal OrbitMover tests authored; pending UE 5.8.3 verification |
| Built-in optional kinematic Mover adapter (internal `OrbitMover` module) | **Experimental**, uses reflection and game-thread pre-physics updates; Chaos/async excluded |
| Chaos solver callbacks and per-body substep gravity | **Not yet implemented** |
| Gravity-aware NavMesh, EQS, AI MoveTo | **Not yet implemented** |
| Ragdoll/cloth/vehicles/water/Niagara/PCG | **Not yet integrated** |
| Multiplayer gravity source replication and prediction | **Not yet supported** |

## Install

1. Extract the ZIP so the folder is `YourProject/Plugins/Orbit/`, with `Orbit.uplugin` inside it.
2. Regenerate Visual Studio project files (if necessary) and build your UE **5.8.3** Editor target.
3. Launch the Editor, open **Edit > Plugins**, and confirm Orbit is enabled.
4. Project-wide options are under **Project Settings > Plugins > Orbit**.
5. Place an `Orbit Gravity Source` actor from the Place Actors panel or search for `OrbitGravitySource`.

No Epic Engine files should be changed. This is an unverified source package, not a precompiled binary.

## Optional Orbit Mover integration (inside Orbit)

The entire ZIP installs as **one plugin**: `YourProject/Plugins/Orbit/`. For Mover characters, enable Epic's Experimental **Mover** plugin in your project, restart/rebuild as required, and add **Orbit Mover Gravity** to an actor that has a synchronous kinematic Mover component. The same Orbit install works **without** Mover enabled: the adapter simply finds no active Mover component.

This integration uses Mover's public Blueprint-reflected gravity acceleration and Up overrides, sampled from the shared Orbit subsystem. No Mover headers or Mover build dependency are linked into Orbit. In this iteration, overrides update on the game thread at **pre-physics tick** with a tick prerequisite when supported, not via Mover's typed simulation callback. It is **not validated** for all simulation-timing configurations; do not treat it as a rollback or Chaos Mover implementation.

Blueprint nodes: `Set Orbit Mover Gravity Enabled` and `Refresh Orbit Mover Gravity`. See [`Docs/MOVER_INTEGRATION.md`](Docs/MOVER_INTEGRATION.md).

## Editor icons (introduced in 0.1.1)

Orbit now includes an **Editor-only** `OrbitEditor` module for Slate class-icon registration. The existing gameplay module remains free of editor/Slate dependencies.

| Resource | Current use |
| --- | --- |
| `Resources/Icon128.png` | Plugin Browser thumbnail (128x128, supplied artwork) |
| `Resources/Icons/OrbitActor_16.svg` | `AOrbitGravitySource` class icon in the World Outliner, class pickers and similar editor views |
| `Resources/Icons/Orbit-Icon.svg` | `UOrbitCharacterGravityComponent` and built-in `UOrbitMoverGravityComponent` class icons in component pickers; registered at 16/20/32px for future menus/toolbars |
| `Resources/Icons/OrbitAsset_64.svg` | `AOrbitGravitySource` class thumbnail, including applicable class/Blueprint browser views |

There is **no standalone Orbit Content Browser asset class** in this iteration. The 64px artwork is used for the existing source actor class thumbnail and is rasterized to `Resources/Icons/OrbitBillboard.png` for an Editor-only, selectable billboard component. The billboard uses a session-cached transient texture; no Content Browser asset is created. No toolbar is registered yet.

**Verification:** Restart the Editor after building so the new Slate style is loaded. Check **Edit > Plugins** for the plugin icon, place an `Orbit Gravity Source` and check its World Outliner icon, inspect the source class thumbnail in class selection views, then open a Character Blueprint's **Add Component** picker for `Orbit Character Gravity Component`. Rendering remains untested against the user's actual UE 5.8.3 installation.

## Character Movement adapter (0.1.9)

Add **Orbit Character Gravity Component** to a Character Blueprint. It now samples the Character query and updates both `SetGravityDirection()` and `GravityScale` (on by default) to match the sampled acceleration magnitude, rather than only rotating the gravity vector. When leaving all matching sources, it restores the Character Movement direction and scale captured before Orbit first took control. An explicit zero-strength field sets `GravityScale` to 0 while keeping orientation stable.

For planets and twisted hallways, optionally enable **Align Actor to Gravity**. This rotates the Character's Actor/capsule to local Up while preserving its projected forward heading; response speed is editable during PIE. The option is **off by default** because existing controller/camera schemes often own rotation. Disable `Use Controller Rotation Yaw` and any competing actor-rotation logic in your test Character before enabling. This is an experimental single-player orientation adapter, **not** complete camera, controller, locomotion, or network prediction support.

New pure Blueprint nodes: `Get Gravity Tangent Basis` and `Make Gravity Aligned Rotation`. See `Docs/COMPONENTS_AND_BLUEPRINT_API.md` and `Docs/ITERATION_010.md`.

## First physics test

1. Make a new test level. Use a static-mesh cube with **Simulate Physics** enabled and normal **Enable Gravity** checked.
2. Add an **Orbit Gravity Source** at a location away from the cube.
3. Set **Shape: Point**, **Direction: Inward**, **Strength: 980**, **Falloff: Constant** and **Max Distance: 0** (unlimited).
4. Press Play. The cube should accelerate toward the source position, not toward world -Z. Existing native body gravity is disabled while Orbit owns the component.
5. Stop PIE. In a normal PIE workflow, the editor copy of the actor remains unchanged.
6. Reverse the field direction and repeat. Switch to **Axis / Outward** for cylindrical or ringworld behavior.
7. For a spline habitat, use **Spline**, modify `GravitySpline` control points and enable `bShowGravityPreview` on the actor to visualize sample arrows.

**Note:** Orbit does not create ground or collision geometry. The designer must provide a suitably curved mesh and collision. A gravity source is not a planet mesh.

## Gravity source settings

| Setting | Behavior |
| --- | --- |
| Shape | Point, Axis, Directional, Volume, Spline |
| Direction | Inward, Outward, Vortex Inward/Outward (Point/Axis/Spline), Spline Up or Spline Down (last two are spline-only) |
| Vortex Spin | Signed direction / magnitude for the vortex (positive clockwise, negative counterclockwise). In Spiral Capture, scales angular speed. 0 = radial, without velocity capture. |
| Vortex Physics Mode | For simulated rigid bodies under Vortex Inward: Spiral Capture (default) or Continuous Force (legacy, may eject bodies) |
| Vortex Convergence Rate | Fractional rate at which the desired spiral approaches its axis/centerline (default 0.5 per second) |
| Vortex Angular Rate | Desired angular speed in degrees per second at abs(Spin)=1 (default 63) |
| Vortex Response Rate | How rapidly a simulated body steers toward the desired flow (default 6 per second) |
| Vortex Max Flow Speed | Maximum target speed for Spiral Capture (default 1500 cm/s) |
| Vortex Max Acceleration Factor | Steering acceleration limit relative to local field Strength after falloff (default 3x) |
| Strength | Magnitude in cm/s², default 980 |
| Falloff | Constant, Linear within Max Distance, or Inverse Square |
| Max Distance | Zero means unlimited. For Axis, distance is radial to the axis; for Spline, distance to its closest curve section |
| Inverse Square Reference Distance | Strength is specified at this distance, and capped closer to center |
| Combine | Override or Additive |
| Priority | Higher-priority override wins. Additive sources above its priority still apply |
| Enabled | Toggle the source at runtime or in-editor |
| Affect Physics / Affect Characters | Channel flags evaluated by the common gravity field |
| Limit To Box | Optional extra rotated box mask; distinct from Volume Shape. Volume always uses its own shape boundary |
| Box Half Extents | Per-axis half extents of the Box Volume and/or extra box mask |
| Volume Shape | Box, Sphere, Cylinder, Capsule. Actual influence bounds, not visuals only |
| Volume Radius | Sphere radius, Cylinder radius, Capsule radius |
| Volume Half Height | Cylinder height from center to cap; Capsule total half-height including rounded caps |
| Spline Sample Spacing | Approximate spline-to-polyline sampling interval in cm |
| Show Gravity Preview | 3D sampling of the authored field in editor and PIE (cyan instantaneous acceleration arrows) |
| Show Streamlines | Separate purple flow lines tracing the acceleration field; can be displayed alone or with arrows |
| Streamline Density | Relative 1–10 seed distribution and line count over the same displayed region; higher values reveal local field variation |
| Streamline Max Lines / Steps | Default 32 lines and 64 RK2 tracing steps per line; editor preview cost limits |
| Streamline Length | Maximum traced distance relative to the displayed source extent (default 2x) |
| Streamline Max Segments | Total per-source line-segment budget (default 2048) independent of vector arrow budget |
| Streamline Direction Markers / Thickness | Optional small arrows along each traced line and adjustable line weight |
| Fit Preview to Max Distance | Enabled by default; expands arrows through the finite range instead of stopping at Preview Extent |
| Show Max Distance Boundary | Blue wireframe: sphere for Point/Directional, matching capped selected Volume shape, radial cylinder for Axis, sampled tube for Spline |
| Max Distance 0 (unlimited) | Shows only the finite Preview Extent rather than an infinite visualization |
| Show Volume Bounds | Draw a green wireframe of the volume boundary even when gravity arrows are disabled |
| Preview Density | Relative visualization density 1–10, independent of the field size; 3–12 positions per axis, or corresponding spline tube samples |
| Preview Max Arrows | Optional cap on emitted debug arrows; default 2048. High density can be costly in editor. |
| Preview Extent | Visualization size for unbounded fields and optional preview cap; also Axis boundary drawing length (the field itself stays infinite along the axis) |
| Preview Arrow Length / Scale by Strength | Set arrow length; optionally scale relative to local acceleration magnitude |

### Live editing during gameplay

Gravity Source field properties are `EditAnywhere, BlueprintReadWrite` and the runtime world subsystem rebuilds source snapshots every tick. Changing a source in a running PIE world, or modifying its exposed properties from Blueprint/C++, updates the field on the following tick. Moving, rotating and changing spline point data is also supported, but spline snapshots currently rebuild each frame and can be costly. Project Settings are configuration settings and are not an in-game tuning UI. Editor preview drawing is compiled only in editor builds. Orbit sources are not replicated and changes will not automatically synchronize in multiplayer.

### Spiral Capture and field-line previews

The original Vortex Inward continuously applied tangential acceleration, which could pump velocity into a body until it escaped from the central region. `Vortex Physics Mode: Spiral Capture` is now the default for Vortex Inward on simulated rigid bodies. It uses the body's current velocity to guide it toward a converging rotational flow, including braking excessive tangential speed as the orbit tightens. `Continuous Force` preserves the original behavior for intentionally chaotic effects. Vortex Outward retains the original force-based approach; non-physics gravity sampling and Character Movement direction queries still return the instantaneous acceleration field. Cyan arrows and purple streamlines illustrate that field, not the velocity-dependent rigid-body capture force nor actual collision trajectories. No change to the Chaos substep integration status.

**Streamlines vs trajectories:** Streamlines show the direction of the gravity field at successive positions, not the future trajectory of an object with existing velocity. They never simulate inertia, restitution, collisions or physics time steps. For vortex debugging, enable streamlines to see how the vector field spirals; enable cyan arrows as well to inspect local acceleration. For unlimited sources, Preview Extent limits the seed region and maximum trace length; finite fields terminate at their actual influence boundaries. Streamline previews display this source by itself, not the combined result of overlapping sources.

**Vortex directions:** For Point, Axis, and Spline, **Vortex Inward / Vortex Outward** combine inward/outward acceleration with an orbiting tangent. `Vortex Spin` is a signed *tangent-to-radial acceleration ratio*, **not** angular velocity: `0` = purely radial, `+1` = 45° clockwise, `-1` = 45° counterclockwise. At large absolute values the acceleration is mostly tangential, so bodies may orbit instead of entering/exiting the source quickly. Clockwise means viewed from positive source local Z looking toward negative Z; for splines, viewed from positive spline tangent looking backwards along the spline. Point vortex uses the actor's local +Z as its spin axis. Changing source rotation (or reversing a spline's point order) changes the spin reference. The magnitude always remains determined by Strength and falloff. These modes are not supported as actual swirl fields on Directional/Volume shapes; those retain ordinary directional behavior. They do not automatically rotate a character's camera or capsule.

**Directions:** For Point, Axis and Spline, Inward means toward the center/axis/curve, Outward means away. For Directional and Volume, Inward means the actor's local **-Z**, and Outward means its local **+Z**. For Spline Up, gravity follows the spline's authored Up vector; Spline Down is the opposite of authored Up. Spline point roll changes the oriented gravity direction.

**Axis:** The axis runs along the source actor's **local Z direction**. Rotate the *Gravity Source actor* 90 degrees about its local Y axis to turn a vertical axis into a horizontal one. Gravity must remain perpendicular to the **rotated** axis. It currently extends infinitely in both axial directions, subject to an optional rotated box mask.

**Spline:** The curve is sampled into line segments. The closest point on these segments defines the field. Closed loop splines work by connecting the ends; heavy, self-intersecting or dynamically moving curves are not yet optimized.

**Corkscrew corridor:** Set Shape = Spline, draw the spline along the corridor's centerline, Direction = **Spline Down (Oriented)**, and author the spline point **Roll** values to keep its Up direction pointing toward the local ceiling. `Max Distance` can confine influence around the corridor, but the current bound is radial, not an actual corridor-shaped collision volume. Orbit's existing character component only sets gravity direction; rotation of the capsule, camera, and controller is still an unfinished movement-integration milestone.

**Volume:** Box uses Box Half Extents. Sphere uses Volume Radius. Cylinder uses Volume Radius and Volume Half Height and is aligned to local Z. Capsule uses Volume Radius and total Volume Half Height (including rounded caps). Finite Max Distance caps the selected shape dimensions (Box axes, Sphere radius, Cylinder/Capsule radius and half-height) instead of intersecting with a sphere; Linear falloff follows the selected shape. Select Show Volume Bounds for a viewport wireframe even with gravity arrows off. No Orbit volume shape generates collision geometry. All volumes provide an actor-relative **directional** field, not radial attraction to their boundary.

## Blueprint API

From a world context, use **Sample Orbit Gravity**. The `FOrbitGravitySample` result contains:

- **Acceleration:** World-space acceleration (cm/s²).
- **Down / Up:** Unit vectors from the result; Up defaults to world +Z if no valid direction exists.
- **Magnitude:** Acceleration length in cm/s².
- **Has Influence:** Whether a custom Orbit field contributed; can be true for a zero-gravity/null direction.
- **Has Valid Direction:** Whether acceleration is nonzero and a local Up direction is meaningful.
- **Dominant Source ID:** Diagnostic source ID for the current runtime instance, not a replicated identifier.

Use **Project Onto Gravity Plane** to remove movement along local Up, and **Gravity Up From Acceleration** to safely handle null directions. The `Orbit World Subsystem` can also be queried directly.

## Optional Character Movement bridge

Add an **Orbit Character Gravity Component** to a Blueprint based on `ACharacter`.

It samples the Character channel and updates `UCharacterMovementComponent::SetGravityDirection()` every tick. It intentionally **does not** rotate the pawn/capsule, camera, controller, or animation setup. Full gravity-relative character locomotion requires further validation and is a later milestone.

Do not assume this adapter supports network prediction or every movement mode yet.

## Physics participation

Eligible, newly discovered `UPrimitiveComponent` instances with **Simulate Physics** and **Enable Gravity** on are managed automatically when at least one active physics-affecting Orbit source exists.

- **`Orbit.Ignore`** component tag: Excludes the component from Orbit gravity.
- **`Orbit.Force`** component tag: Includes a component whose original Enable Gravity was off.
- **Project Settings: Include Initially Gravity Disabled Bodies**: Alternative to setting `Orbit.Force` individually.
- Orbit records each managed component's original Enable Gravity value, disables native gravity to avoid double application, and restores the original value when Orbit stops managing it.
- Newly spawned components are picked up during the next scan, default every 0.2 seconds. Change **Physics Discovery Interval** to `0` for per-frame discovery at a higher cost.
- If no matching Orbit field affects a point, the default setting uses that world's WorldSettings gravity. When fallback is disabled, eligible bodies with at least one channel-compatible source enter zero gravity outside its influence; bodies with no compatible channel retain native gravity.

### Gravity Channels (introduced in 0.1.4)

Orbit has three source/receiver **Gravity Channels**, similar to Unreal's Lighting Channels and independent of physical collision channels:

- Both **Gravity Sources** and ordinary actors default to **Channel 0 only**.
- To change an actor, add **Orbit Gravity Receiver Component** and check channels 0/1/2 in its Details panel.
- A source influences a receiver when **at least one enabled channel matches**. A source or receiver with all channels disabled matches nothing.
- The same rule applies to Physics, Characters, and actor-based Blueprint gravity queries.
- A mismatched source will not claim an ordinary physics body or disable that body's native gravity.
- Existing `Physics / Character / General` query type is a separate integration selector, not one of the three Gravity Channels.

Three channels are stored in a three-bit mask. Channel matching is a cheap bitwise comparison; the cost is dominated by physics/body discovery and field evaluations, not the number of channel bits.

### Resting physics (experimental in 0.1.4)

In **Project Settings > Plugins > Orbit > Physics > Rest**, `Stabilize Resting Rigid Bodies` is on by default. Orbit avoids reapplying gravity to sleeping bodies unless the sampled field changes significantly. For supported low-speed, single-body static meshes in stable contact along local gravity, an optional rest timer puts the body to sleep. Use the component tag `Orbit.NoRest` to opt out. Rest stabilization does not adjust the physics material's bounce or change physical damping, so some bounciness may remain with game-thread forces until Chaos substep integration.

### Physics limitations in 0.1.4

This uses game-thread `UPrimitiveComponent::AddForce(..., bAccelChange=true)` once per game tick, **not** a Chaos physics-thread callback. It is suitable for early experiments with ordinary rigid bodies. It does not guarantee accurate substep forces, correct skeletal multi-body physics, sleeping-body behavior, or advanced vehicle/cloth/destruction behavior. The same source evaluator is built to support a future solver-level integration.

## Tests and documentation

- `Docs/ITERATION_001.md`: original gravity foundation deliverables and decision log.
- `Docs/ITERATION_002.md`: icon integration implementation, scope and verification checklist.
- `Docs/COMPATIBILITY.md`: implementation and validation status, without inflated support claims.
- `Docs/TEST_PLAN.md`: step-by-step Editor, physics, field and packaging smoke tests.
- `Docs/ARCHITECTURE.md`: module design, extension contracts and future roadmap.
- `Docs/COMPONENTS_AND_BLUEPRINT_API.md`: maintained reference for the five base Orbit components, built-in Orbit Mover component, 30 core Blueprint functions and 2 Mover functions.
- `Docs/MOVER_INTEGRATION.md`: maintained reference for functionality **added by Orbit** for Epic Mover, its component/nodes, backend support status, limitations and tests.
- `Docs/GRAVITY_SOURCE_ACTOR.md`: maintained guide for the placeable Gravity Source Actor, shapes, properties, channels, vortex, debug visualization and gameplay examples.
- `Docs/Orbit_Master_Roadmap.md`: living project-wide roadmap.
- `Source/Orbit/Private/Tests/OrbitFieldTests.cpp`: 30 authored base Unreal automation tests under `Orbit.Field.*`.
- `Source/OrbitMover/Private/Tests/OrbitMoverTests.cpp`: four internal Mover tests under `Orbit.Mover.*`.

## Character orientation regression diagnostics (v0.2.8)

If the Character stops turning after enabling Orbit Controls facing, select the **runtime Character instance during PIE**, then select **Orbit Character Controls** and enable `Draw Locomotion Debug` in its live Details. Read `Last Facing Debug Status`, `Debug Tick Count`, `Native Movement Callback Count`, `Tick Facing Fallback Count`, and `Orbit Move Input Count`. Debug arrows now draw even when facing ownership is not active. White indicates gravity Up; blue shows the requested Orbit input; green shows tangent velocity; yellow shows Character forward. Missing blue with increasing green indicates movement that did not pass through Orbit's input bridge, in which case the v0.2.8 velocity-facing fallback should still face the actor (if locally controlled). A zero `Debug Tick Count` indicates that the component is not ticking or that the runtime component is not the instance being inspected.

This does not automatically rewire Manny/Quinn's Animation Blueprint: consult [`Docs/ANIMATION_INTEGRATION.md`](Docs/ANIMATION_INTEGRATION.md).

## Release status

This is an **experimental source-first developer iteration**. The host environment does not contain the Unreal 5.8.3 SDK or UnrealBuildTool, so no actual Unreal compilation or runtime test has been performed here. Please provide the full Unreal build log if you encounter a compile error, and we can resolve it against the actual 5.8.3 engine headers.

## Character Reliability: v0.2.1

To test the Third Person sphere, use [`Docs/ITERATION_012.md`](Docs/ITERATION_012.md) and [`Docs/COMPONENTS_AND_BLUEPRINT_API.md`](Docs/COMPONENTS_AND_BLUEPRINT_API.md). Add **Orbit Character Controls** (optional) and forward existing IA_Move/IA_Look actions manually. The source's **Set Gravity Strength** Blueprint node refreshes its runtime world field immediately. In PIE, always edit the running **PIE-world** source, not the editor-world clone. Low-gravity near-floor landing uses UE's own collision checks and remains experimental.

Required maintained references: [`Docs/GRAVITY_SOURCE_ACTOR.md`](Docs/GRAVITY_SOURCE_ACTOR.md), [`Docs/COMPONENTS_AND_BLUEPRINT_API.md`](Docs/COMPONENTS_AND_BLUEPRINT_API.md), [`Docs/MOVER_INTEGRATION.md`](Docs/MOVER_INTEGRATION.md).


## Character follow-up (0.2.2)

The latest pass focuses on player testing around a sphere. Gravity Source properties changed directly through the editor-world Details panel during PIE now attempt to synchronize the same edited property to a matching PIE-world source (**Mirror Editor Changes to PIE**, default on), with a visible mirror-count diagnostic. The native Character Gravity landing assist now uses `K2_FindFloor` instead of erroneously revalidating a shortened-capsule floor hit as a full landing hit. New read-only native floor diagnostics help distinguish a collision detection failure from a too-large gap. This assist is experimental, and the reported hover still needs a new PIE test.

`Orbit Character Controls` adds **Face Movement Direction** (on by default), smoothing the Character's facing toward movement input on the gravity tangent plane while leaving the camera independently oriented. Two new **actor-friendly** Blueprint wrappers, `Apply Orbit Gravity Relative Move` / `Apply Orbit Gravity Relative Look`, take `ACharacter*` (can default to Self in a Character Blueprint); the original instance-method versions still require the Orbit Character Controls component Target.

New Blueprint gravity frame helpers construct a local-Up frame from an explicit Up or an Actor-aware Orbit query, then convert relative/world transforms. See `Docs/COMPONENTS_AND_BLUEPRINT_API.md` for exact node signatures and `Docs/ITERATION_013.md` for setup, test expectations, known limitations and UE 5.8.3 verification status. All three maintained docs were updated; the Mover backend itself is unchanged.


## Native Third Person planet testing (Iteration 014)

Testing a fall from initial spawn is not equivalent to landing after jumping. Starting in v0.2.3 Orbit observes near-floor falling **after** native Character Movement, instead of probing before the movement step. The landing assist still requires a sweep-validated, walkable native floor and never fabricates a hit. Its maximum approach speed defaults to 600 cm/s to cover common low-gravity starting drops; the previous limit of 100 cm/s excluded a 400 cm drop even at Strength 196. The fix is experimental until verified in PIE. Watch `Last Landing Assist Result`, `Last Native Floor Distance`, `Last Landing Descent Speed`, `Pre First Landing Checks`, and `Landing Assist Count` on the live Orbit Character Gravity component.

For Manny / Quinn locomotion, the ordinary template Animation Blueprint may still use **world XY ground speed** and/or 2D direction calculations. On a planet those values are not invariant across the surface. Use the new Blueprint node **Get Gravity Relative Locomotion** on the character to read `Ground Speed`, `Forward Speed`, `Right Speed`, and `Movement Direction Degrees` in the local tangent plane, and route values into the existing AnimBP locomotion variables. This does not mutate an Animation Blueprint asset automatically. See [`Docs/ITERATION_014.md`](Docs/ITERATION_014.md) for setup and troubleshooting.

## Two-planet gravity fields and editor placement (Iteration 015)

In v0.2.4 two overlapping equal-priority Point/Override sources began choosing the nearer center. In v0.2.5 this is superseded by configurable Strongest Influence (default), Blended Influence and Legacy Priority Override. An actual planet-to-planet jump still requires sufficient launch velocity and overlapping/reachable source ranges; the gravity direction may switch sharply near the midpoint. See [`Docs/ITERATION_015.md`](Docs/ITERATION_015.md).

In the Level Editor, select one or more ordinary level actors and choose **Right-click > Orbit > Orient to Gravity** to align their local +Z to the sampled gravity Up at each pivot. Supports Undo; skips sources, unmatched fields and zero-gravity points. This authoring command does not continuously orient moving actors.

### Iteration 046 authoring compatibility

See [Dual Corner Bounds and Volume Direction Modes](Docs/ITERATION_046.md) for migration and validation details.

### Volume direction authoring (Iteration 047)

For Volume sources, **Volume Direction Mode** controls the effective direction. **Field Direction** remains editable only for **Directional (Legacy)** volumes and other field shapes; it is disabled but preserved for other Volume modes. Axis-direction modes are labeled **Away From Local Z Axis** and **Toward Local Z Axis**, and work for all Volume shapes. See [Iteration 047](Docs/ITERATION_047.md).

### Gravity-aware AI waypoint movement (experimental)

Add `Orbit AI Path Follower` to an Orbit gravity-controlled Character and call `FollowWaypoints`, `FollowSphericalArc`, or `FollowNativeNavigationPath` to follow routes using gravity-tangent movement input. This is an opt-in follower, not a spherical NavMesh or replacement for native AI MoveTo. See `Docs/ITERATION_067.md`.


## Iteration 073: Native AI Controller and Behavior Tree integration (v0.2.71)

Orbit now includes the optional `AOrbitAIController` and `UBTTask_OrbitMoveTo` for gravity-relative spherical navigation. A possessed `ACharacter` needs `UOrbitAIPathFollowerComponent` and compatible gravity/movement setup. The controller exposes **Move Orbit To Location**, **Move Orbit To Actor**, and **Stop Orbit Movement**. The Behavior Tree task accepts an Actor or Vector Blackboard key plus a spherical center, radius and sampling settings; it reports success/failure and respects abort. It can run under any native `AAIController` whose Character owns the follower, not only `AOrbitAIController`. Avoid running native Recast `Move To` and Orbit movement concurrently.

Spherical Actor tracking recalculates routes only after a configurable displacement and reports target destruction as failure. Each accepted move has a request ID and terminal result (`Succeeded`, `Failed`, `Aborted`), preventing an older task from cancelling a newer move. Spherical route generation is synchronous and not a persistent NavMesh, native PathFollowingComponent replacement, EQS provider, or network-predicted movement. See `Docs/ITERATION_073.md`.

### Gravity Debug Volume (v0.2.93)

The placeable **Orbit Debug Volume Actor** samples the combined gravity field across a bounded 3D grid. Configure the gravity channel, density, arrow color, length and **arrow thickness**. **Evaluation Mode** defaults to *Automatic (Interval)*; switch to *Manual (Refresh Only)* to freeze a world-space field snapshot, then use **Refresh Gravity Preview** in the Actor Details panel or Blueprint to update it. Appearance-only edits redraw cached values without querying gravity. See [Iteration 083](Docs/ITERATION_083.md) for verification steps and snapshot behavior.


### StateTree possession lifecycle (v0.3.0 Alpha)
The Orbit native StateTree Move task binds optional parameters, captures its controller/pawn at entry and fails if possession changes during execution. Request cleanup remains identity-scoped. See `Docs/ITERATION_090.md`.
