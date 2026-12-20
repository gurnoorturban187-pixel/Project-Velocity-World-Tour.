# Development roadmap

## Milestone 1 — foundation
- [x] Unreal Engine project descriptor and C++ module skeleton
- [x] Enhanced Input and Chaos Vehicles plugin declarations
- [ ] Verify editor compilation with the selected UE5 installation

## Milestone 2 — driving prototype
- [ ] Chaos Vehicles pawn and wheel setup
- [ ] Steering, throttle, brake, handbrake and nitro input actions
- [ ] Chase camera with speed-sensitive lag
- [ ] Handling presets and telemetry debug HUD

## Milestone 3 — first playable circuit
- [ ] Small Japan-inspired test circuit using original or licensed assets
- [ ] Checkpoints, lap timing and race results
- [ ] Mobile touch controls and scalable graphics

## Later
- Garage and progression; Russia and Switzerland regions
- Offline mission set
- Backend identity, cloud saves and rankings
- Multiplayer after server authority and network testing
- Android, iOS and Windows profiling and QA

## Physics approach
Start with Chaos Vehicles. Tune mass, center of mass, suspension, wheel friction, steering response, brake torque and differential settings against measured in-game handling goals. Do not claim simulation fidelity until tested.
