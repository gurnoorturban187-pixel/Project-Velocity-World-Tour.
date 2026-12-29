# Player vehicle setup (Unreal Engine 5.6)

`AVelocityPlayerCar` is the C++ base for the first player-driven Chaos vehicle. It provides input bindings and a configurable third-person chase camera. It is not a complete vehicle asset: a compatible skeletal mesh, wheel classes, input assets and tuning are still required.

## Required content setup

1. Compile the project in Unreal Engine 5.6 and create a Blueprint child of `AVelocityPlayerCar`.
2. Assign a vehicle skeletal mesh with the correct physics asset and wheel bone names.
3. Configure the Chaos vehicle movement component with four matching wheel setup entries and Chaos wheel classes.
4. Tune the engine torque curve, transmission, steering curve, brake torque, suspension, mass and tire friction for the selected mesh.
5. Create one Input Mapping Context and four Input Actions, then assign them on the Blueprint child.
6. Set the vehicle Blueprint as the default pawn in the active GameMode.

## Enhanced Input asset configuration

| Action | Value type | Suggested mappings |
|---|---|---|
| Throttle | Axis1D | W / gamepad right trigger |
| Brake | Axis1D | S / gamepad left trigger |
| Steering | Axis1D | A = -1, D = +1 / left stick X |
| Handbrake | Boolean | Space / gamepad face button |

The mapping context is added in `PawnClientRestart` rather than relying only on `BeginPlay`. This matters because a pawn can begin play before a PlayerController possesses it.

For Android, create a separate touch-control UI and route its input into the same Enhanced Input actions. Desktop keyboard mappings alone do not create mobile on-screen controls.

## Camera tuning

The Blueprint exposes camera distance, height, pitch and lag speed. The values are applied in `OnConstruction`, so editor changes update the spring arm without requiring a new C++ default.

## Visual quality

For the intended realistic racing look, use a licensed sports-car skeletal mesh, suitable wheel assets, PBR paint/glass/rubber/metal materials, and a separate racing-livery material or decal. A detailed road, foliage, mountains, lighting, reflections and post-process settings are separate environment-art tasks. C++ cannot create those finished assets by itself.

## Verification checklist

This code has not yet been compiled or run in Unreal Editor 5.6. After compiling and assigning assets, verify:

- [ ] The Blueprint pawn is possessed by the player.
- [ ] The mapping context is active after possession.
- [ ] Throttle and brake return to zero when released.
- [ ] Steering returns to neutral and has the expected direction.
- [ ] Handbrake engages and releases.
- [ ] Wheel rotation, suspension and tire contact behave correctly.
- [ ] Camera collision and follow lag work around corners.
- [ ] Android touch controls are tested on a packaged device build.

Do not treat the vehicle as gameplay-ready until these checks pass on the target hardware.
