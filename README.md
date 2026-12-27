# GD-Recorder

GD-Recorder is a Geometry Dash / Geode mod designed to record real gameplay faithfully. It must not change physics, inputs, hitboxes, level visibility, or the result of a run.

## Current status — 0.2.0 configuration foundation

This release adds a pause-menu entry that opens the mod's persistent settings panel. The entry reuses the stock Resume button texture, leaves the original Resume button intact, and never starts recording automatically.

The settings panel now stores the planned configuration between sessions:

- **Video:** resolution, target FPS, bitrate, and hardware encoding preference.
- **Audio:** Game audio or Jukebox source, microphone capture, Audio Cleaner, and cleanup intensity.
- **Output:** export with microphone, export without microphone, and destination folder.

**Important:** this is still not a functional video recorder. The capture engine, hardware encoder, independent audio routing, microphone capture, and MP4 export are not implemented. There is no Start Recording action in this build. The settings are saved for the later recording backend and do not currently change gameplay or audio.

## Planned implementation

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

Target declared by this project: Geometry Dash 2.2091, Android ARM64, Geode 6.2.0. The workflow build must pass before the package is considered installable, and runtime behavior still requires device testing.
