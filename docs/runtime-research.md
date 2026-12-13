# Runtime research: Meta XR Simulator

## Why it is a candidate

Meta XR Simulator is a Windows OpenXR runtime that presents a simulated Meta device profile to an application. It can run without a physical headset.

Official documentation:
- Overview: https://developers.meta.com/vr/documentation/native/xrsim-intro/
- Camera tracking: https://developers.meta.com/vr/documentation/unity/xrsim-camera-tracking/
- Windows download: https://developers.meta.com/vr/downloads/package/meta-xr-simulator-windows/

## Relevant capabilities

The v207+ camera tracking feature can use a computer webcam to provide:
- Head rotation / look direction.
- Up to two hands, with 21 camera landmarks retargeted to 26 OpenXR hand joints.

The camera tracker does **not** move the simulated headset position and does **not** generate controller button actions. Movement and button input need separate handling.

The simulator reports a device profile such as Quest 2, Quest 3, Quest 3S, Quest Pro or Rift S. It is an API-level OpenXR simulation, not an Android/Quest operating-system emulator.

## Compatibility questions to test

Meta XR Simulator is a strong first candidate, but Roblox compatibility is not confirmed.

1. Can a neutral OpenXR test app create a session and enumerate the simulated device?
2. Does the Roblox PC client create an OpenXR session with this runtime?
3. Does Jujutsu Shenanigans detect VR and expose its VR mode?
4. Which controller actions are available through the simulator's input mapping?
5. Can the webcam hand tracking be consumed by the game, or will we need virtual controller input mapping?

Do not assume support for a Meta device profile guarantees Roblox or JJS compatibility.

## Alternative to compare

ASVR is a SteamVR virtual HMD/controller driver for desktop testing:
https://github.com/keithbradner/driver_asvr

It exposes a virtual headset and two controllers, but its Roblox/OpenXR compatibility still needs testing. Do not install both runtimes at once; only one OpenXR runtime is active at a time.
