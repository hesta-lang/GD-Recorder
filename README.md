# GD-Recorder

GD-Recorder is a Geometry Dash / Geode mod designed to record real gameplay faithfully. It must not change physics, inputs, hitboxes, level visibility, or the result of a run.

## Current status — 0.3.0 interface and configuration

This version adds a temporary white-square button to the pause menu. Pressing it opens the Geode settings panel, where preferences are grouped into these sections:

- **General:** recording profile, start-on-resume preference, estimated file size, and filename template.
- **Video:** resolution (1080p default), 30/60 FPS target, bitrate, and hardware encoding preference.
- **Audio:** game audio or Jukebox Recording source, microphone, Audio Cleaner, and level monitor preference.
- **Export:** MP4 variants with and without microphone and destination folder.
- **Clips:** enable automatic clips, start percentage, minimum death percentage, clip on level completion, and pre-roll.
- **Recording Library:** sorting and file-size display preferences.
- **Device Diagnostics:** hardware encoder detection and device capability display preferences.

Geode stores these settings between sessions. The pause-menu button is only a placeholder and does not start or stop recording.

## Not implemented yet

The capture engine, hardware encoder, audio routing, Jukebox bridge, microphone capture, MP4 export, automatic clip extraction, file-size estimator, audio meters, recording manager, and live device diagnostics are not functional in this build. The new settings only define the intended configuration and do not claim those systems are operational.

## Planned recording behavior

- One continuous main recording per session, including deaths and level restarts.
- Stop the main recording manually from the recorder panel or automatically when leaving the level.
- Opening the recorder panel must never appear in the exported video.
- Clips are separate extracts from the continuous recording. A configured run starts at the selected percentage and is saved if the player dies at or above the death threshold, or completes the level.
- The main recording continues while a clip is extracted.

## Performance goals

Target 1080p60 on a broad range of devices where hardware capabilities permit it. Prefer Android MediaCodec hardware encoding, GPU-side capture/scaling, reusable bounded buffers, and asynchronous processing. The mod must report unsupported configurations rather than fabricate frames or promise performance the device cannot deliver.

## Integrity constraints

No speed manipulation, hidden obstacles, input automation, hitbox or physics changes, reconstruction of failed attempts, or synchronization tricks. The recording must represent the actual run.

## Build

GitHub Actions builds the Android ARM64 package using the official Geode build action. The workflow does not modify the Geometry Dash APK.

Target declared by this project: Geometry Dash 2.2091, Android ARM64, Geode 6.2.0. A successful CI build is required before the package is considered installable, and runtime behavior still requires device testing.
