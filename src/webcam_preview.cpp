#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>

#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char** argv) {
    int camera_index = 0;
    if (argc > 1) {
        try {
            camera_index = std::stoi(argv[1]);
        } catch (...) {
            std::cerr << "Usage: webcam_preview.exe [camera-index]\n";
            return 2;
        }
    }

    cv::VideoCapture camera(camera_index, cv::CAP_DSHOW);
    if (!camera.isOpened()) {
        camera.open(camera_index, cv::CAP_ANY);
    }
    if (!camera.isOpened()) {
        std::cerr << "Could not open camera " << camera_index << ".\n"
                  << "Try another index, for example: webcam_preview.exe 1\n";
        return 1;
    }

    camera.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    camera.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    camera.set(cv::CAP_PROP_FPS, 30);

    std::cout << "Webcam preview started on camera " << camera_index
              << ". Press Q or Esc in the preview window to exit.\n";

    const std::string window_name = "Roblox Webcam VR - Camera Preview";
    cv::namedWindow(window_name, cv::WINDOW_NORMAL);

    auto last_fps_time = std::chrono::steady_clock::now();
    int frames = 0;
    double fps = 0.0;

    while (true) {
        cv::Mat frame;
        if (!camera.read(frame) || frame.empty()) {
            std::cerr << "Camera stopped returning frames.\n";
            break;
        }

        ++frames;
        const auto now = std::chrono::steady_clock::now();
        const double elapsed =
            std::chrono::duration<double>(now - last_fps_time).count();
        if (elapsed >= 1.0) {
            fps = frames / elapsed;
            frames = 0;
            last_fps_time = now;
        }

        std::ostringstream status;
        status << "Camera " << camera_index << " | "
               << frame.cols << "x" << frame.rows << " | "
               << std::fixed << std::setprecision(1) << fps << " FPS";
        cv::putText(frame, status.str(), cv::Point(12, 28),
                    cv::FONT_HERSHEY_SIMPLEX, 0.65,
                    cv::Scalar(40, 220, 40), 2, cv::LINE_AA);

        cv::imshow(window_name, frame);
        const int key = cv::waitKey(1);
        if (key == 27 || key == 'q' || key == 'Q' ||
            cv::getWindowProperty(window_name, cv::WND_PROP_VISIBLE) < 1) {
            break;
        }
    }

    camera.release();
    cv::destroyAllWindows();
    std::cout << "Webcam preview stopped.\n";
    return 0;
}
