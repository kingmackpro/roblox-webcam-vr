#include <openxr/openxr.h>

#include <conio.h>
#include <chrono>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

namespace {
void print_result(const char* operation, XrResult result) {
    std::cout << operation << ": "
              << (XR_SUCCEEDED(result) ? "success" : "FAILED")
              << " (XrResult " << static_cast<int>(result) << ")\n";
}

bool has_extension(const std::vector<XrExtensionProperties>& extensions,
                   const char* name) {
    for (const auto& extension : extensions) {
        if (std::strcmp(extension.extensionName, name) == 0) {
            return true;
        }
    }
    return false;
}

bool load_hand_tracking_functions(
    XrInstance instance,
    PFN_xrCreateHandTrackerEXT& create_tracker,
    PFN_xrDestroyHandTrackerEXT& destroy_tracker,
    PFN_xrLocateHandJointsEXT& locate_joints) {
    const auto load = [instance](const char* name, PFN_xrVoidFunction* function) {
        return xrGetInstanceProcAddr(instance, name, function);
    };

    return XR_SUCCEEDED(load("xrCreateHandTrackerEXT",
                             reinterpret_cast<PFN_xrVoidFunction*>(&create_tracker))) &&
           XR_SUCCEEDED(load("xrDestroyHandTrackerEXT",
                             reinterpret_cast<PFN_xrVoidFunction*>(&destroy_tracker))) &&
           XR_SUCCEEDED(load("xrLocateHandJointsEXT",
                             reinterpret_cast<PFN_xrVoidFunction*>(&locate_joints)));
}

struct HandState {
    XrHandTrackerEXT tracker{XR_NULL_HANDLE};
    XrHandJointLocationsEXT locations{XR_TYPE_HAND_JOINT_LOCATIONS_EXT};
    std::vector<XrHandJointLocationEXT> joints;
};
} // namespace

int main() {
    std::cout << "Roblox Webcam VR - live OpenXR tracking\n"
                 "=======================================\n";

    uint32_t extension_count = 0;
    XrResult result = xrEnumerateInstanceExtensionProperties(
        nullptr, 0, &extension_count, nullptr);
    if (XR_FAILED(result)) {
        print_result("xrEnumerateInstanceExtensionProperties", result);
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

    const bool headless_supported =
        has_extension(extensions, XR_MND_HEADLESS_EXTENSION_NAME);
    const bool hand_tracking_supported =
        has_extension(extensions, XR_EXT_HAND_TRACKING_EXTENSION_NAME);

    std::cout << "XR_MND_headless: "
              << (headless_supported ? "available" : "not available") << "\n";
    std::cout << "XR_EXT_hand_tracking: "
              << (hand_tracking_supported ? "available" : "not available") << "\n";

    if (!headless_supported) {
        std::cerr << "\nThis runtime does not advertise XR_MND_headless. "
                     "A graphics-backed session will be needed instead.\n";
        return 2;
    }

    std::vector<const char*> enabled_extensions{XR_MND_HEADLESS_EXTENSION_NAME};
    if (hand_tracking_supported) {
        enabled_extensions.push_back(XR_EXT_HAND_TRACKING_EXTENSION_NAME);
    }

    XrInstanceCreateInfo instance_info{XR_TYPE_INSTANCE_CREATE_INFO};
    std::strncpy(instance_info.applicationInfo.applicationName,
                 "Roblox Webcam VR", XR_MAX_APPLICATION_NAME_SIZE - 1);
    instance_info.applicationInfo.applicationVersion = 1;
    std::strncpy(instance_info.applicationInfo.engineName,
                 "Native OpenXR", XR_MAX_ENGINE_NAME_SIZE - 1);
    instance_info.applicationInfo.engineVersion = 1;
    instance_info.applicationInfo.apiVersion = XR_CURRENT_API_VERSION;
    instance_info.enabledExtensionCount =
        static_cast<uint32_t>(enabled_extensions.size());
    instance_info.enabledExtensionNames = enabled_extensions.data();

    XrInstance instance = XR_NULL_HANDLE;
    result = xrCreateInstance(&instance_info, &instance);
    print_result("xrCreateInstance", result);
    if (XR_FAILED(result)) {
        return 3;
    }

    XrInstanceProperties runtime{XR_TYPE_INSTANCE_PROPERTIES};
    result = xrGetInstanceProperties(instance, &runtime);
    if (XR_SUCCEEDED(result)) {
        std::cout << "Runtime: " << runtime.runtimeName << " "
                  << XR_VERSION_MAJOR(runtime.runtimeVersion) << "."
                  << XR_VERSION_MINOR(runtime.runtimeVersion) << "."
                  << XR_VERSION_PATCH(runtime.runtimeVersion) << "\n";
    }

    XrSystemGetInfo system_info{XR_TYPE_SYSTEM_GET_INFO};
    system_info.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    XrSystemId system_id = XR_NULL_SYSTEM_ID;
    result = xrGetSystem(instance, &system_info, &system_id);
    print_result("xrGetSystem(HMD)", result);
    if (XR_FAILED(result)) {
        xrDestroyInstance(instance);
        return 4;
    }

    XrSessionCreateInfo session_info{XR_TYPE_SESSION_CREATE_INFO};
    session_info.systemId = system_id;
    XrSession session = XR_NULL_HANDLE;
    result = xrCreateSession(instance, &session_info, &session);
    print_result("xrCreateSession(headless)", result);
    if (XR_FAILED(result)) {
        std::cerr << "The runtime advertised headless sessions but rejected "
                     "session creation. We will need a graphics-backed session.\n";
        xrDestroyInstance(instance);
        return 5;
    }

    XrReferenceSpaceCreateInfo space_info{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    space_info.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    space_info.poseInReferenceSpace.orientation.w = 1.0f;
    XrSpace local_space = XR_NULL_HANDLE;
    result = xrCreateReferenceSpace(session, &space_info, &local_space);
    print_result("xrCreateReferenceSpace(LOCAL)", result);
    if (XR_FAILED(result)) {
        xrDestroySession(session);
        xrDestroyInstance(instance);
        return 6;
    }

    PFN_xrCreateHandTrackerEXT create_tracker = nullptr;
    PFN_xrDestroyHandTrackerEXT destroy_tracker = nullptr;
    PFN_xrLocateHandJointsEXT locate_joints = nullptr;
    HandState left;
    HandState right;

    if (hand_tracking_supported &&
        load_hand_tracking_functions(instance, create_tracker,
                                     destroy_tracker, locate_joints)) {
        for (HandState* hand : {&left, &right}) {
            hand->joints.resize(XR_HAND_JOINT_COUNT_EXT,
                                {XR_TYPE_HAND_JOINT_LOCATIONS_EXT});
            hand->locations.jointCount =
                static_cast<uint32_t>(hand->joints.size());
            hand->locations.jointLocations = hand->joints.data();
        }

        XrHandTrackerCreateInfoEXT tracker_info{
            XR_TYPE_HAND_TRACKER_CREATE_INFO_EXT};
        tracker_info.hand = XR_HAND_LEFT_EXT;
        tracker_info.handJointSet = XR_HAND_JOINT_SET_DEFAULT_EXT;
        result = create_tracker(session, &tracker_info, &left.tracker);
        print_result("xrCreateHandTrackerEXT(left)", result);

        tracker_info.hand = XR_HAND_RIGHT_EXT;
        result = create_tracker(session, &tracker_info, &right.tracker);
        print_result("xrCreateHandTrackerEXT(right)", result);
    } else if (hand_tracking_supported) {
        std::cout << "Hand-tracking functions could not be loaded.\n";
    }

    std::cout << "\nWaiting for the OpenXR session. Press Q to quit.\n";
    bool session_running = false;
    bool quit = false;
    uint64_t frame_number = 0;

    while (!quit) {
        while (_kbhit()) {
            const int key = _getch();
            if (key == 'q' || key == 'Q' || key == 27) {
                quit = true;
            }
        }
        if (quit) {
            break;
        }

        XrEventDataBuffer event{XR_TYPE_EVENT_DATA_BUFFER};
        while (xrPollEvent(instance, &event) == XR_SUCCESS) {
            if (event.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED) {
                const auto* changed =
                    reinterpret_cast<const XrEventDataSessionStateChanged*>(&event);
                std::cout << "Session state: " << changed->state << "\n";

                if (changed->state == XR_SESSION_STATE_READY && !session_running) {
                    XrSessionBeginInfo begin_info{XR_TYPE_SESSION_BEGIN_INFO};
                    begin_info.primaryViewConfigurationType =
                        XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
                    result = xrBeginSession(session, &begin_info);
                    print_result("xrBeginSession", result);
                    session_running = XR_SUCCEEDED(result);
                } else if (changed->state == XR_SESSION_STATE_STOPPING &&
                           session_running) {
                    xrEndSession(session);
                    session_running = false;
                } else if (changed->state == XR_SESSION_STATE_EXITING ||
                           changed->state == XR_SESSION_STATE_LOSS_PENDING) {
                    quit = true;
                }
            }
            event = {XR_TYPE_EVENT_DATA_BUFFER};
        }

        if (!session_running) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            continue;
        }

        XrFrameWaitInfo wait_info{XR_TYPE_FRAME_WAIT_INFO};
        XrFrameState frame_state{XR_TYPE_FRAME_STATE};
        result = xrWaitFrame(session, &wait_info, &frame_state);
        if (XR_FAILED(result)) {
            print_result("xrWaitFrame", result);
            break;
        }

        XrFrameBeginInfo begin_frame{XR_TYPE_FRAME_BEGIN_INFO};
        result = xrBeginFrame(session, &begin_frame);
        if (XR_FAILED(result)) {
            print_result("xrBeginFrame", result);
            break;
        }

        XrViewLocateInfo view_info{XR_TYPE_VIEW_LOCATE_INFO};
        view_info.viewConfigurationType =
            XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
        view_info.displayTime = frame_state.predictedDisplayTime;
        view_info.space = local_space;

        XrViewState view_state{XR_TYPE_VIEW_STATE};
        uint32_t view_count = 0;
        result = xrLocateViews(session, &view_info, &view_state, 0,
                               &view_count, nullptr);
        std::vector<XrView> views(view_count, {XR_TYPE_VIEW});
        if (XR_SUCCEEDED(result) && view_count > 0) {
            result = xrLocateViews(session, &view_info, &view_state,
                                   view_count, &view_count, views.data());
        }

        if (XR_FAILED(result)) {
            print_result("xrLocateViews", result);
        }

        if (XR_SUCCEEDED(result) && view_count > 0 &&
            (view_state.viewStateFlags & XR_VIEW_STATE_POSITION_VALID_BIT) &&
            (view_state.viewStateFlags & XR_VIEW_STATE_ORIENTATION_VALID_BIT)) {
            const auto& pose = views[0].pose;
            if (frame_number % 30 == 0) {
                std::cout << std::fixed << std::setprecision(3)
                          << "\rHead position (local): x=" << pose.position.x
                          << " y=" << pose.position.y
                          << " z=" << pose.position.z;
            }
        } else if (frame_number % 30 == 0) {
            std::cout << "\rHead pose not valid yet.";
        }

        const auto update_hand = [&](HandState& hand, const char* label) {
            if (hand.tracker == XR_NULL_HANDLE || !locate_joints) {
                return;
            }
            XrHandJointsLocateInfoEXT locate_info{
                XR_TYPE_HAND_JOINTS_LOCATE_INFO_EXT};
            locate_info.baseSpace = local_space;
            locate_info.time = frame_state.predictedDisplayTime;
            hand.locations.isActive = XR_FALSE;
            const XrResult hand_result =
                locate_joints(hand.tracker, &locate_info, &hand.locations);
            if (XR_SUCCEEDED(hand_result) && hand.locations.isActive) {
                const auto& wrist = hand.joints[XR_HAND_JOINT_WRIST_EXT];
                if (wrist.locationFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT) {
                    std::cout << "\n" << label << " wrist: x="
                              << wrist.pose.position.x << " y="
                              << wrist.pose.position.y << " z="
                              << wrist.pose.position.z;
                }
            }
        };
        update_hand(left, "Left");
        update_hand(right, "Right");

        XrFrameEndInfo end_info{XR_TYPE_FRAME_END_INFO};
        end_info.displayTime = frame_state.predictedDisplayTime;
        end_info.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
        end_info.layerCount = 0;
        end_info.layers = nullptr;
        const XrResult end_result = xrEndFrame(session, &end_info);

        if (XR_FAILED(end_result)) {
            print_result("xrEndFrame", end_result);
            break;
        }
        ++frame_number;
    }

    if (session_running) {
        xrEndSession(session);
    }
    if (destroy_tracker) {
        if (left.tracker != XR_NULL_HANDLE) destroy_tracker(left.tracker);
        if (right.tracker != XR_NULL_HANDLE) destroy_tracker(right.tracker);
    }
    xrDestroySpace(local_space);
    xrDestroySession(session);
    xrDestroyInstance(instance);

    std::cout << "\n\nTracking application stopped cleanly.\n";
    return 0;
}
