# Roblox Webcam VR

A desktop VR experiment targeting Roblox PC and Jujutsu Shenanigans, using webcam-based head and hand tracking instead of a physical headset.

The goal is to expose a simulated OpenXR headset and controllers to Roblox, then drive them from the existing [cam-screen-vr](https://github.com/kingmackpro/cam-screen-vr) tracking project.

## Status: Milestone 0 — project setup

- [x] Repository initialized.
- [ ] Verify a Windows desktop OpenXR simulator can expose an HMD and controllers.
- [ ] Verify Roblox PC detects the simulated HMD.
- [ ] Verify Jujutsu Shenanigans enters its VR mode.
- [ ] Connect webcam head tracking.
- [ ] Connect hand tracking and controller inputs.

This repository does not yet emulate a headset or inject tracking into Roblox.

## Initial target machine

- Windows 11 Pro, build 26300
- Intel Core i7-10850H
- NVIDIA Quadro RTX 4000 Max-Q (8 GB)
- Intel UHD Graphics
- Built-in HP HD webcam

## Architecture

```text
cam-screen-vr (webcam tracking)
          | local tracking stream
          v
roblox-webcam-vr
  |-- runtime discovery and diagnostics
  |-- webcam-to-OpenXR pose adapter
  |-- virtual controller mapping
  |-- calibration and preview
          |
          v
Windows OpenXR runtime / simulated HMD
          |
          v
Roblox PC -> Jujutsu Shenanigans
```

Prefer a maintained simulator with documented simulated HMD/controller support over writing a custom OpenXR runtime.

## Development setup

Use Python 3.12:

```powershell
py -3.12 -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install --upgrade pip
python -m pip install -e ".[dev]"
pytest
```

Run the read-only OpenXR registry diagnostic:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\diagnose-openxr.ps1
```

## Compatibility and safety

- Use the official Roblox client and supported runtime interfaces.
- Do not modify Roblox binaries, bypass client protections, or interfere with anti-cheat systems.
- A simulated OpenXR device being available does not guarantee an experience implements VR.
- Test Roblox PC detection and JJS game-level VR support as separate milestones.
