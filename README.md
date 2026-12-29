# PROJECT VELOCITY: WORLD TOUR

A cross-platform Unreal Engine 5.6 3D racing game targeting Windows, Android and iOS.

## Current development status

**Vehicle C++ foundation committed — not yet a playable or compiled build.**

The repository currently includes `AVelocityPlayerCar`, a Chaos wheeled-vehicle pawn base with:
- Enhanced Input bindings for throttle, brake, steering and handbrake.
- A configurable third-person spring-arm chase camera.
- Input mapping-context registration after local pawn possession.
- Input clamping and null-safe movement-component access.

The code has not yet been compiled or gameplay-tested in Unreal Engine 5.6. A vehicle skeletal mesh, physics asset, wheel classes, Input Actions, Mapping Context, Blueprint child, GameMode setup and test map are still required.

## Planned experience

- World-tour regions inspired by Japan, Russia and Switzerland.
- Physics-led handling: steering, suspension, tire grip, braking and drift tuning.
- Nitro boost, chase camera, race HUD and garage.
- Offline events first; multiplayer and cloud progression in later milestones.
- Scalable rendering and touch controls for mobile devices.

## Requirements

- Unreal Engine 5.6.
- Visual Studio 2022 with the Game development with C++ workload for Windows development.
- Android Studio / Android SDK and NDK for Android packaging.
- macOS with Xcode and Apple signing setup for iOS packaging.

## Open the project

1. Install the matching Unreal Engine version and required platform toolchains.
2. Open `ProjectVelocityWorldTour.uproject`.
3. Allow Unreal to generate project files and compile the C++ module.
4. Follow `Documentation/VEHICLE_SETUP.md` to configure the first vehicle Blueprint and input assets.
5. Complete the verification checklist before treating the prototype as playable.

## Repository structure

- `Source/ProjectVelocityWorldTour/` — C++ gameplay module.
- `Source/ProjectVelocityWorldTour/Vehicle/` — player vehicle implementation.
- `Config/` — Unreal project configuration.
- `Documentation/` — setup and engineering notes.

## Large assets and security

Do not commit packaged builds or huge raw media files directly. Use Git LFS for suitable source assets and separate release/build storage for large packages. Never commit passwords, signing keys, API secrets or service credentials. Confirm third-party asset licenses before adding assets.

## Milestones

1. Foundation and source-control structure.
2. First vehicle Blueprint, wheel setup, input assets and verified driving prototype.
3. Small Japan-inspired test circuit.
4. Race loop: checkpoints, lap timing, results and garage UI.
5. Expand to Russia and Switzerland; add offline missions.
6. Backend identity, cloud saves, rankings and multiplayer.
7. Android, iOS and Windows optimization and QA.

## License

The repository currently uses the MIT License. Third-party assets and code retain their own license terms.
