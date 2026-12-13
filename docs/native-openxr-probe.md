# Native OpenXR probe

The first native Windows milestone deliberately avoids Unity and graphics APIs.

The `openxr_probe` executable:
1. Enumerates extensions advertised by the active OpenXR runtime.
2. Checks for `XR_EXT_hand_tracking`.
3. Creates an OpenXR instance.
4. Prints the runtime name and version.
5. Requests an HMD system and prints its basic properties.

It does not create an OpenXR session, render a view, create hand trackers, emulate controllers, or connect to Roblox.

## Build on Windows

Requirements: Visual Studio 2022 C++ build tools, CMake, Git, and vcpkg.

This repository pins a known-compatible vcpkg registry baseline in `vcpkg-configuration.json`. Keep that file in place; do not run `vcpkg x-update-baseline` for this build.

Open an x64 Native Tools Command Prompt for VS 2022, then from the repository root:

    set VCPKG_ROOT=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\vcpkg
    "%VCPKG_ROOT%\vcpkg.exe" install --triplet x64-windows
    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows
    cmake --build build --config Release
    .\build\Release\openxr_probe.exe

Enable Meta XR Simulator as the active OpenXR runtime before running the probe.

## Success criteria

- `xrCreateInstance` succeeds.
- Runtime name identifies the active runtime.
- `xrGetSystem(HMD)` succeeds and returns a system name.

The runtime may or may not advertise `XR_EXT_hand_tracking`. Record the actual result rather than assuming support.
