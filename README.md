# Roblox Webcam VR

A desktop VR experiment targeting Roblox PC and Jujutsu Shenanigans, using webcam-based head and hand tracking instead of a physical headset.

The goal is to expose a simulated OpenXR headset and controllers to Roblox, then drive them from the existing [cam-screen-vr](https://github.com/kingmackpro/cam-screen-vr) tracking project.

## Current milestone: native OpenXR probe

Unity is not part of the required workflow. The first native C++ application is `openxr_probe`.

It checks:
- Which OpenXR runtime is active and can create an instance.
- Whether the runtime advertises `XR_EXT_hand_tracking`.
- Whether the runtime returns a head-mounted-display system.

See [docs/native-openxr-probe.md](docs/native-openxr-probe.md) for build instructions.

The vcpkg registry is pinned in `vcpkg-configuration.json` to avoid a known incompatibility between the bundled Visual Studio vcpkg executable and newer port scripts. Do not update that baseline until the toolchain is upgraded and tested.

This probe is diagnostic only. It does not create a graphics session, emulate controllers, or connect to Roblox yet.

## Roadmap

- [x] Repository initialized.
- [x] Add a native C++ OpenXR runtime/HMD probe.
- [ ] Build and run the probe on the target Windows machine.
- [ ] Verify Roblox PC detects the simulated HMD.
- [ ] Verify Jujutsu Shenanigans enters its VR mode.
- [ ] Create a native OpenXR session and inspect view tracking.
- [ ] Connect webcam head tracking.
- [ ] Connect hand tracking and controller inputs.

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
  |-- native OpenXR client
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

Build the native OpenXR probe using the commands in [docs/native-openxr-probe.md](docs/native-openxr-probe.md).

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
