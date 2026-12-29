# First player car setup (Unreal Engine 5.6)

The C++ class `AVelocityPlayerCar` is the player vehicle foundation. It supplies Enhanced Input bindings and a smoothed third-person chase camera. It does not include a car model or wheel assets: those are content assets and must be assigned in the Unreal Editor.

## 1. Create the Blueprint vehicle

1. Compile the C++ project and create a Blueprint child of `VelocityPlayerCar`.
2. Assign a suitable vehicle Skeletal Mesh to the inherited vehicle mesh.
3. Configure the Chaos vehicle movement component with four wheel setup entries and the matching Chaos wheel classes.
4. Tune mass, engine torque curve, transmission, steering curve, brake torque, suspension and tire friction for the selected vehicle.
5. Set the Blueprint as the default pawn in the project GameMode.

## 2. Enhanced Input assets

Create one Input Action for each control and an Input Mapping Context:
- Throttle: Axis1D (W / right trigger)
- Brake: Axis1D (S / left trigger)
- Steering: Axis1D (A and D, with negative and positive values)
- Handbrake: Digital (Space)

Assign the mapping context and four actions to the corresponding properties on the Blueprint child. For gamepad steering, map the left stick X axis to Steering.

## 3. Camera

The C++ class creates a collision-aware spring arm and chase camera. Adjust Camera Distance and Camera Lag Speed on the Blueprint child after testing with the chosen vehicle mesh.

## 4. Visual target

Use a licensed or original sports-car Skeletal Mesh, PBR body paint, glass, rubber and metal materials, plus a separate red racing-livery material/decal setup. The reference image's photorealistic look also requires a detailed environment, lighting and post-processing; C++ alone cannot generate those art assets.

## Verification

This source has not been compiled in Unreal Editor in this environment. After adding the assets and compiling in UE 5.6, verify wheel rotation, suspension contact, steering direction, braking, handbrake behavior and camera collision in a test map.
