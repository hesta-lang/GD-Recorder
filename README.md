# GD-Recorder

GD-Recorder is a Geometry Dash / Geode mod designed to record real gameplay faithfully. It must not change physics, inputs, hitboxes, level visibility, or the result of a run.

## Current status — 0.4.0 custom panel

This build replaces the previous Geode settings screen with a dedicated GD-Recorder popup. The temporary white-square button is inserted into the existing vanilla pause-menu button row and the game's own menu layout positions it. If no compatible vanilla button row exists, the mod does not create a floating corner button.

The dedicated panel has these tabs:

- **General:** recording profile, start-on-resume, size estimate, filename template.
- **Video:** resolution, 30/60 FPS, bitrate, hardware encoder.
- **Audio:** recording audio source, microphone, Audio Cleaner, cleaner intensity, audio monitor.
- **Export:** variants with/without microphone and destination preference.
- **Clips:** automatic clips, clip start percentage, death threshold, completion clips, pre-roll.
- **Library:** sorting and file metadata preferences.
- **Device:** hardware encoder detection and device information preferences.

Values are persisted using the mod's saved-value storage and are no longer declared as Geode settings. Each value button cycles through its available choices.

## Not implemented yet

The capture engine, hardware encoder, audio routing, Jukebox bridge, microphone capture, MP4 export, automatic clip extraction, file-size estimator, audio meters, recording manager, and live device diagnostics are not functional. This build implements the panel and preference storage only.

## Planned recording behavior

- One continuous main recording per session, including deaths and level restarts.
- Stop the main recording manually from the recorder panel or automatically when leaving the level.
- Opening the recorder panel must never appear in the exported video.
- Clips are separate extracts from the continuous recording. A configured run starts at the selected percentage and is saved if the player dies at or above the death threshold, or completes the level.
- The main recording continues while a clip is extracted.

## Performance goals

Target 1080p60 on devices whose hardware supports it. Prefer Android MediaCodec hardware encoding, GPU-side capture/scaling, reusable bounded buffers, and asynchronous processing. Unsupported configurations must be reported rather than fabricated.

## Integrity constraints

No speed manipulation, hidden obstacles, input automation, hitbox or physics changes, reconstruction of failed attempts, or synchronization tricks. Recordings must represent actual gameplay.

## Build target

Geometry Dash 2.2091, Android ARM64, Geode 6.2.0. GitHub Actions builds the mod package; runtime layout and interaction still require testing on the target Android device.
