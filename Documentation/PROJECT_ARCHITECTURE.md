# Project Velocity — gameplay architecture

## Engineering principles

1. Keep engine-facing gameplay in small C++ classes with clear ownership.
2. Keep art assets, tuning data and UI layout in Unreal assets where designers can iterate safely.
3. Build and verify an offline driving loop before introducing networking or cloud services.
4. Treat Android as a performance-constrained target: scalable quality, touch controls and device testing are required.
5. Never mark a feature complete until it has been compiled and tested in the target Unreal Engine version.

## Current vehicle boundary

`AVelocityPlayerCar` owns:
- The player vehicle's chase spring arm and camera.
- References to the driving Input Mapping Context and four driving Input Actions.
- Translation of Enhanced Input values into Chaos vehicle movement inputs.

The vehicle Blueprint/content setup owns:
- The actual vehicle skeletal mesh and physics asset.
- Wheel classes, wheel bone names and wheel setup entries.
- Engine, transmission, steering, braking, suspension and tire tuning.
- Input Action and Input Mapping Context assets.
- Visual materials, liveries and audio.

The active GameMode owns the choice of default player pawn. The vehicle class does not force a content asset that may not exist yet.

## Suggested next implementation order

1. Add and configure a licensed vehicle skeletal mesh and four wheel assets.
2. Create the vehicle Blueprint and Enhanced Input assets.
3. Compile in Unreal Engine 5.6 and validate the driving controls.
4. Add a small greybox test track with collision, start and finish markers.
5. Implement a race-state component for countdown, checkpoint order, lap count and finish results.
6. Add a HUD that reads race state without owning vehicle physics.
7. Profile on the intended Android device and introduce scalable graphics settings.
8. Add extra world-tour locations and online systems only after the offline loop is stable.

## Current verification gap

The repository's C++ source is committed but has not been compiled or run in Unreal Engine 5.6 in this development environment. No claim of successful vehicle simulation, Android packaging or frame-rate performance should be made until those tests are completed.
