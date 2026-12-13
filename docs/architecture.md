# Architecture and milestones

## Goal

Use webcam tracking as input for a simulated OpenXR headset and two controllers, allowing Roblox PC to detect a VR device without a physical HMD.

## Three separate problems

1. **Device availability:** a Windows OpenXR runtime must expose an HMD and controllers to applications.
2. **Roblox compatibility:** Roblox PC must detect that runtime and enter VR.
3. **Tracking bridge:** webcam-derived poses and gestures must drive the simulated devices.

Passing one stage does not prove the next stage works.

## Milestones

### M0 — host diagnostics
Record Windows, GPU, camera and OpenXR configuration. Avoid modifying system runtime settings during diagnostics.

### M1 — simulated device detection
Select a maintained Windows-compatible OpenXR simulator. Verify it exposes an HMD and two controllers, then test enumeration with an OpenXR diagnostic app and Roblox.

### M2 — Jujutsu Shenanigans compatibility
Launch the experience through the official Roblox PC client. Check whether the experience offers VR Shenanigans mode and record working actions and bindings. Do not assume platform VR support guarantees game VR support.

### M3 — tracking bridge
Consume the versioned tracking stream from cam-screen-vr. Add calibration, smoothing, tracking-loss handling and coordinate transforms. Feed data through the simulator's documented interfaces.

### M4 — usability
Add a desktop preview, calibration UI, recenter/pause/emergency-disable controls, and latency tuning.

## Design constraints

- Prefer documented OpenXR APIs and simulator interfaces.
- Keep webcam tracking independent from the selected runtime.
- Fail safely when the camera is unavailable or tracking is stale.
- Never retain stale poses after tracking loss.
