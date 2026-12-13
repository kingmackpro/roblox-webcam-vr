# Native OpenXR tracking session

The repository now includes two native Windows tools: an OpenCV webcam preview and a headless OpenXR tracking diagnostic. The webcam preview is the first camera milestone; it does not yet convert camera images into tracking poses.

It:
1. Enables `XR_MND_headless` and, when advertised, `XR_EXT_hand_tracking`.
2. Creates an HMD session and LOCAL reference space.
3. Starts the session when the runtime reports READY.
4. Locates stereo views each frame and prints the head position.
5. Creates left/right hand trackers and prints wrist positions when valid.
6. Runs until you press Q or the runtime exits.

This is a tracking diagnostic. It does not render a VR view, create controller input, or connect to Roblox.

## Build on Windows

Requirements: Visual Studio 2022 C++ build tools, CMake, Git, and vcpkg.

This repository pins a compatible vcpkg registry baseline in `vcpkg-configuration.json`. Keep that file in place; do not run `vcpkg x-update-baseline` for this build.

From an x64 Native Tools Command Prompt for VS 2022, at the repository root:

    set VCPKG_ROOT=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\vcpkg
    "%VCPKG_ROOT%\vcpkg.exe" install --triplet x64-windows
    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows
    cmake --build build --config Release
    .\build\Release\openxr_probe.exe

Enable Meta XR Simulator as the active OpenXR runtime before running the application. Keep the simulator running. Press Q in the console to exit.

## Expected result

The runtime should transition the session to READY and then RUNNING. If the runtime supports headless sessions, the console should continuously update the head position. Hand wrist coordinates appear when hand tracking is active and joint positions are valid.

If `xrCreateSession(headless)` fails, capture the full console output. The next fallback is a graphics-backed OpenXR session.
