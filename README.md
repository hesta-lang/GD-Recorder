# GD-Recorder

GD-Recorder is a Geometry Dash / Geode mod designed to record real gameplay faithfully. It must not change physics, inputs, hitboxes, level visibility, or the result of a run.

## Current status — 0.1.0 foundation

This initial increment adds project metadata, CMake configuration, an Android ARM64 CI workflow, and a PauseLayer hook. The hook attempts to clone the stock Resume icon for a separate recorder entry. If the expected Resume node is not found, it logs a warning rather than inserting a substitute icon.

The pause-menu entry currently opens a status notice. It is not a functional recorder yet: frame capture, encoding, audio routing, microphone capture, and MP4 export remain unimplemented.

## Planned modules

1. CaptureEngine: capture actual rendered frames without changing gameplay.
2. Encoder: hardware video encoding where supported.
3. AudioRouter: independent Live and Recording audio paths.
4. JukeboxBridge: select Recording music without changing what the player hears.
5. Microphone capture: optional separate microphone track.
6. ExportManager: produce MP4 variants with and without microphone audio.
7. AudioCleaner: non-destructive cleanup that does not invent or erase gameplay events.

## Integrity constraints

No speed manipulation, hidden obstacles, input automation, hitbox or physics changes, reconstruction of failed attempts, or synchronization tricks. The recording must represent the actual run.

## Build

GitHub Actions builds the Android ARM64 package using the official Geode build action. The workflow does not modify the Geometry Dash APK.

Initial target: Geometry Dash 2.2091, Android ARM64, Geode. Other versions and architectures are not claimed as supported yet.
