#include <openxr/openxr.h>

#include <algorithm>
#include <cstring>
#include <iostream>
#include <vector>

namespace {
bool has_extension(const std::vector<XrExtensionProperties>& extensions,
                   const char* name) {
    return std::any_of(extensions.begin(), extensions.end(),
        [name](const XrExtensionProperties& extension) {
            return std::strcmp(extension.extensionName, name) == 0;
        });
}

void print_result(const char* operation, XrResult result) {
    std::cout << operation << ": "
              << (XR_SUCCEEDED(result) ? "success" : "FAILED")
              << " (XrResult " << static_cast<int>(result) << ")\n";
}
} // namespace

int main() {
    std::cout << "Roblox Webcam VR - native OpenXR probe\n"
                 "======================================\n\n";

    uint32_t extension_count = 0;
    XrResult result = xrEnumerateInstanceExtensionProperties(
        nullptr, 0, &extension_count, nullptr);
    if (XR_FAILED(result)) {
        print_result("xrEnumerateInstanceExtensionProperties(count)", result);
        return 1;
    }

    std::vector<XrExtensionProperties> extensions(
        extension_count, {XR_TYPE_EXTENSION_PROPERTIES});
    result = xrEnumerateInstanceExtensionProperties(
        nullptr, extension_count, &extension_count, extensions.data());
    if (XR_FAILED(result)) {
        print_result("xrEnumerateInstanceExtensionProperties(list)", result);
        return 1;
    }

    const bool hand_tracking =
        has_extension(extensions, XR_EXT_HAND_TRACKING_EXTENSION_NAME);
    std::cout << "Available extensions: " << extension_count << "\n";
    std::cout << "XR_EXT_hand_tracking: "
              << (hand_tracking ? "available" : "not advertised") << "\n\n";

    XrInstanceCreateInfo create_info{XR_TYPE_INSTANCE_CREATE_INFO};
    std::strncpy(create_info.applicationInfo.applicationName,
                 "Roblox Webcam VR Probe", XR_MAX_APPLICATION_NAME_SIZE - 1);
    create_info.applicationInfo.applicationVersion = 1;
    std::strncpy(create_info.applicationInfo.engineName,
                 "Native OpenXR", XR_MAX_ENGINE_NAME_SIZE - 1);
    create_info.applicationInfo.engineVersion = 1;
    create_info.applicationInfo.apiVersion = XR_CURRENT_API_VERSION;

    XrInstance instance = XR_NULL_HANDLE;
    result = xrCreateInstance(&create_info, &instance);
    print_result("xrCreateInstance", result);
    if (XR_FAILED(result)) {
        std::cout << "The active runtime did not create an OpenXR instance.\n";
        return 2;
    }

    XrInstanceProperties instance_properties{XR_TYPE_INSTANCE_PROPERTIES};
    result = xrGetInstanceProperties(instance, &instance_properties);
    print_result("xrGetInstanceProperties", result);
    if (XR_SUCCEEDED(result)) {
        std::cout << "Runtime: " << instance_properties.runtimeName << "\n";
        std::cout << "Runtime version: "
                  << XR_VERSION_MAJOR(instance_properties.runtimeVersion) << "."
                  << XR_VERSION_MINOR(instance_properties.runtimeVersion) << "."
                  << XR_VERSION_PATCH(instance_properties.runtimeVersion) << "\n";
    }

    XrSystemGetInfo system_info{XR_TYPE_SYSTEM_GET_INFO};
    system_info.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    XrSystemId system_id = XR_NULL_SYSTEM_ID;
    result = xrGetSystem(instance, &system_info, &system_id);
    print_result("xrGetSystem(HMD)", result);

    if (XR_SUCCEEDED(result)) {
        XrSystemProperties properties{XR_TYPE_SYSTEM_PROPERTIES};
        result = xrGetSystemProperties(instance, system_id, &properties);
        print_result("xrGetSystemProperties", result);
        if (XR_SUCCEEDED(result)) {
            std::cout << "System name: " << properties.systemName << "\n";
            std::cout << "Max swapchain image: "
                      << properties.graphicsProperties.maxSwapchainImageWidth
                      << " x "
                      << properties.graphicsProperties.maxSwapchainImageHeight
                      << "\n";
        }
    } else {
        std::cout << "The runtime did not return an HMD system.\n";
    }

    xrDestroyInstance(instance);
    std::cout << "\nProbe finished. No graphics session or Roblox input was created.\n";
    return XR_SUCCEEDED(result) ? 0 : 3;
}
