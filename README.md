# PROJECT VELOCITY: WORLD TOUR

A cross-platform Unreal Engine 5 3D racing game targeting Windows, Android and iOS.

## Current status
**Foundation scaffold — not yet a playable game.** This repository is being prepared for an Unreal Engine 5 C++ project. Vehicle assets, environments, online services and packaged builds still need implementation and testing in Unreal Editor.

## Planned experience
- World-tour regions inspired by Japan, Russia and Switzerland
- Physics-led handling: steering, suspension, tire grip, braking and drift tuning
- Nitro boost, chase camera, race HUD and garage
- Offline events first; multiplayer and cloud progression in later milestones
- Scalable rendering settings for desktop and mobile

## Requirements
- Unreal Engine 5.6 (or update the project descriptor to your installed UE5 version)
- Visual Studio 2022 with the Game development with C++ workload for Windows development
- Android Studio / Android SDK and NDK for Android packaging
- macOS with Xcode and Apple signing setup for iOS packaging

## Open the project
1. Install the matching Unreal Engine version.
2. Open `ProjectVelocityWorldTour.uproject`.
3. Allow Unreal to generate project files and compile the C++ module.
4. Add game content and maps in Unreal Editor.

## Large assets and security
Do not commit packaged builds or huge raw media files directly. Use Git LFS for suitable source assets and separate release/build storage for large packages. Never commit passwords, signing keys, API secrets or service credentials.

## Milestones
1. Foundation and source-control structure.
2. Driving prototype: Chaos vehicle, input, chase camera and handling tuning.
3. Small Japan-inspired test circuit.
4. Race loop: checkpoints, lap timing, results and garage UI.
5. Expand to Russia and Switzerland; add offline missions.
6. Backend identity, cloud saves, rankings and multiplayer.
7. Android, iOS and Windows optimization and QA.

## License
The repository currently uses the MIT License. Third-party assets and code retain their own license terms.
