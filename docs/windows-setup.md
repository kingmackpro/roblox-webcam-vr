# Windows setup

This guide gathers diagnostics before installing or switching any VR runtime.

## Recorded host

- Windows 11 Pro, build 26300
- Intel Core i7-10850H
- NVIDIA Quadro RTX 4000 with Max-Q Design
- Intel UHD Graphics
- SuperDisplay Virtual Adapter
- NVIDIA driver reported by WMI: 32.0.15.9595

## 1. Inspect the active OpenXR runtime

Run:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\diagnose-openxr.ps1
```

The script reads the OpenXR runtime registry selection and checks whether its manifest exists. It does not change the active runtime.

## 2. Check camera availability

```powershell
Get-PnpDevice -Class Camera |
    Select-Object Status, FriendlyName, InstanceId
```

Also open Windows Camera and confirm the built-in webcam works.

## 3. Check Roblox separately

Use the official Roblox PC client and verify ordinary desktop play before installing or switching runtimes.

## 4. Runtime selection criteria

Before selecting a simulator, verify from its documentation that it:
- Supports Windows 11.
- Exposes a simulated HMD to external OpenXR applications.
- Exposes controllers or provides documented controller simulation.
- Can be selected as the active OpenXR runtime.
- Does not require a physical HMD for its simulator mode.

Do not assume a SteamVR simulated device is automatically visible to every OpenXR application.

## 5. Share back

Send the OpenXR diagnostic output and camera check. Do not share account tokens, cookies, or credentials.
