# Roblox Webcam VR

A desktop VR experiment targeting Roblox PC and Jujutsu Shenanigans, using webcam-based head and hand tracking instead of a physical headset.

The goal is to expose a simulated OpenXR headset and controllers to Roblox, then drive them from the existing [cam-screen-vr](https://github.com/kingmackpro/cam-screen-vr) tracking project.

## Current milestone: native webcam preview

Unity is not part of the required workflow. A native OpenCV preview now opens the HP webcam and displays live frames with resolution/FPS. This confirms camera capture only; pose tracking is the next step.

It:
- Opens a selected Windows camera and displays a live preview.\n- Reports camera resolution and approximate FPS.\n- Detects the active OpenXR runtime and HMD system.
- Enables `XR_MND_headless` for a no-graphics tracking session.
- Enables `XR_EXT_hand_tracking` when advertised.
- Reads stereo view poses each frame and reports head position.
- Reads left/right hand joints and reports wrist positions when valid.
- Runs continuously until Q is pressed.

See [docs/native-openxr-probe.md](docs/native-openxr-probe.md) for build instructions and expected output.

This is a tracking diagnostic, not yet a rendered VR application. It does not emulate controller input or connect to Roblox. Headless session support must be confirmed on the target runtime.

## Roadmap

- [x] Repository initialized.
- [x] Native C++ OpenXR runtime/HMD probe.
- [x] Confirm Meta XR Simulator advertises HMD and hand tracking.
- [ ] Create and run a persistent OpenXR session.
- [ ] Verify live head and hand joint tracking.\n- [ ] Convert webcam face/hand observations into pose data.
- [ ] Verify Roblox PC detects the simulated HMD.
- [ ] Verify Jujutsu Shenanigans enters its VR mode.
- [ ] Connect webcam head tracking.
- [ ] Connect webcam hand tracking and controller inputs.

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
  |-- native OpenXR session
  |-- webcam-to-pose adapter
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

Requirements: Visual Studio 2022 C++ build tools, CMake, Git, and vcpkg.

Build the native OpenXR tracking app using [docs/native-openxr-probe.md](docs/native-openxr-probe.md).

The existing Python tracking tools can be installed separately with Python 3.12:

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
