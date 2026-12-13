cmake_minimum_required(VERSION 3.21)
project(roblox_webcam_vr LANGUAGES CXX)

find_package(OpenXR CONFIG REQUIRED)
find_package(OpenCV CONFIG REQUIRED COMPONENTS core highgui videoio)

add_executable(openxr_probe src/openxr_probe.cpp)
target_compile_features(openxr_probe PRIVATE cxx_std_17)
target_link_libraries(openxr_probe PRIVATE OpenXR::openxr_loader)

add_executable(webcam_preview src/webcam_preview.cpp)
target_compile_features(webcam_preview PRIVATE cxx_std_17)
target_link_libraries(webcam_preview PRIVATE ${OpenCV_LIBS})

if(MSVC)
    target_compile_options(openxr_probe PRIVATE /W4 /permissive-)
    target_compile_options(webcam_preview PRIVATE /W4 /permissive-)
endif()
