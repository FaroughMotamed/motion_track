

#include <opencv2/core.hpp>     // Provides cv::Mat for storing images.
#include <opencv2/highgui.hpp>  // Provides windows, image display, and keyboard input.
#include <opencv2/videoio.hpp>  // Provides camera capture.

#include <cstdint>             // Provides fixed-width integer types.
#include <exception>           // Provides std::exception.
#include <iostream>            // Provides terminal output.


// Print image metadata and, when available, the first BGR pixel.
// Passing by const reference avoids copying the image.
void print_frame_details(const cv::Mat& frame)
{
    std::cout << "\n--- cv::Mat details ---\n";

    // Handle empty images before inspecting their pixels or row stride.
    if (frame.empty()) {
        std::cout << "Empty: yes\n";
        std::cout << "-----------------------\n\n";
        return;
    }

    // Describe the image dimensions.
    std::cout << "Width (columns): " << frame.cols << '\n';
    std::cout << "Height (rows): " << frame.rows << '\n';
    std::cout << "Dimensions: " << frame.dims << '\n';

    // Describe the numeric representation of each pixel.
    std::cout << "Channels per pixel: " << frame.channels() << '\n';
    std::cout << "Depth code: " << frame.depth()
              << " (CV_8U = " << CV_8U << ")\n";
    std::cout << "Type code: " << frame.type()
              << " (CV_8UC3 = " << CV_8UC3 << ")\n";
    std::cout << "Bytes per channel: " << frame.elemSize1() << '\n';
    std::cout << "Bytes per pixel: " << frame.elemSize() << '\n';

    // Calculate the logical data size, excluding padding between rows.
    std::cout << "Total elements (pixels for an image): "
              << frame.total() << '\n';
    std::cout << "Logical image bytes: "
              << frame.total() * frame.elemSize() << '\n';

    // Describe how the image is arranged in memory.
    std::cout << "Row stride (bytes): " << frame.step[0] << '\n';
    std::cout << "Continuous memory: "
              << (frame.isContinuous() ? "yes" : "no") << '\n';
    std::cout << "Submatrix: "
              << (frame.isSubmatrix() ? "yes" : "no") << '\n';
    std::cout << "Empty: no\n";

    // Print the pixel storage address rather than interpreting it as text.
    std::cout << "Pixel data address: "
              << static_cast<const void*>(frame.data) << '\n';

    // Pixel access below applies only to a 2D, three-channel byte image.
    if (frame.dims == 2 && frame.type() == CV_8UC3) {
        const cv::Vec3b pixel = frame.at<cv::Vec3b>(0, 0);

        // Camera colour images normally use BGR channel order.
        std::cout << "First pixel BGR: ("
                  << static_cast<int>(pixel[0]) << ", "
                  << static_cast<int>(pixel[1]) << ", "
                  << static_cast<int>(pixel[2]) << ")\n";
    }

    std::cout << "-----------------------\n\n";
}

int main()
{
    // Catch exceptions so errors are printed instead of terminating silently.
    try {
        // Camera index 0 usually selects the first camera.
        // CAP_ANY lets OpenCV choose an available camera backend.
        cv::VideoCapture camera{0, cv::CAP_DSHOW};

        // Verify that the camera opened successfully.
        if (!camera.isOpened()) {
            std::cerr << "Error: could not open camera 0.\n";
            return 1;
        }

        // Store the title used to identify our preview window.
        const cv::String window_name{"Motion Track - Camera"};

        // Create a window that the user can resize.
        cv::namedWindow(window_name, cv::WINDOW_NORMAL);

        // Hold the current image retrieved from the camera.
        cv::Mat frame;

        // Count successfully retrieved frames.
        std::uint64_t frame_id{0};

        // Explain how to stop the application.
        std::cout << "Camera opened. Press Esc in the preview window to exit.\n";

        // Keep retrieving images until the user exits or capture fails.
        while (true) {
            // Retrieve the next frame. This operation may block.
            const bool retrieved = camera.read(frame);

            // Stop if capture failed or returned an empty image.
            if (!retrieved || frame.empty()) {
                std::cerr << "Error: could not retrieve a camera frame.\n";

                // Close any OpenCV windows before returning.
                cv::destroyAllWindows();
                return 1;
            }

            // Assign the next sequential number to this frame.
            ++frame_id;

            // print frame details
            if (frame_id == 1) {
            print_frame_details(frame);
            }

            // Display the current frame in the preview window.
            cv::imshow(window_name, frame);

            // Print image information occasionally to avoid flooding the terminal.
            if (frame_id % 30 == 0) {
                std::cout << "Frame: " << frame_id
                          << " | Width: " << frame.cols
                          << " | Height: " << frame.rows
                          << '\n';
            }

            // Process window events and briefly wait for keyboard input.
            // This is necessary for the preview window to remain responsive.
            const int key = cv::waitKey(1);

            // Esc has key code 27.
            if (key == 27) {
                break;
            }

            // Also stop when the user closes the preview window.
            const double visible =
                cv::getWindowProperty(window_name, cv::WND_PROP_VISIBLE);

            if (visible < 1.0) {
                break;
            }
        }

        // Close the preview window after normal completion.
        cv::destroyAllWindows();

        // The camera is released automatically when its object leaves scope.
        return 0;
    }
    catch (const std::exception& error) {
        // Report errors raised by OpenCV or the standard library.
        std::cerr << "Error: " << error.what() << '\n';

        // Returning a nonzero value indicates failure.
        return 1;
    }
}