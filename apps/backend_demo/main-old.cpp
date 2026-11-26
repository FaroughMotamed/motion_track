

#include <opencv2/core.hpp>     // Provides cv::Mat for storing images.
#include <opencv2/highgui.hpp>  // Provides windows, image display, and keyboard input.
#include <opencv2/videoio.hpp>  // Provides camera capture.

#include <cstdint>              // Provides fixed-width integer types.
#include <exception>            // Provides std::exception.
#include <iostream>             // Provides terminal output.

#include <chrono>               // Provides steady_clock for measuring elapsed time.
#include <iomanip>              // Provides formatting for the FPS output.
#include <string>               // Provides std::string for the window name.

#include <opencv2/imgproc.hpp> // Provides putText.
#include <sstream>            // Provides string formatting.


// Print the format reported by the capture backend and the returned image type.
void print_capture_format(
    const cv::VideoCapture& camera,
    const cv::Mat& frame)
{
    // FOURCC identifies the capture format reported by the backend.
    const int fourcc =
        static_cast<int>(camera.get(cv::CAP_PROP_FOURCC));

    // Decode the four-character code from its packed integer representation.
    // Replace nonprintable characters so unsupported values remain readable.
    char format[5]{};

    for (int index = 0; index < 4; ++index) {
        const int character = (fourcc >> (8 * index)) & 0xFF;

        format[index] = (character >= 32 && character <= 126)
            ? static_cast<char>(character)
            : '?';
    }

    // Terminate the character array as a C-style string.
    format[4] = '\0';

    // Report the negotiated format, if the backend exposes it.
    std::cout << "\nReported capture FOURCC: " << format
              << " | Numeric code: " << fourcc << '\n';

    // Report the conversion setting exposed by the backend.
    // Some backends do not support this property.
    std::cout << "Reported CONVERT_RGB setting: "
              << camera.get(cv::CAP_PROP_CONVERT_RGB) << '\n';

    // Report the representation actually delivered to our application.
    std::cout << "Returned frame: "
              << frame.cols << " x " << frame.rows
              << " | Channels: " << frame.channels()
              << " | Bytes per pixel: " << frame.elemSize()
              << " | Type code: " << frame.type() << '\n';

    // Identify common matrix representations without assuming colour order.
    if (frame.type() == CV_8UC3) {
        std::cout << "Returned storage: CV_8UC3"
                  << " (normally BGR with default capture conversion).\n";
    }
    else if (frame.type() == CV_8UC2) {
        std::cout << "Returned storage: CV_8UC2"
                  << " (could be packed YUYV; verify the format).\n";
    }
}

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
        const std::string window_name{"Motion Track - Camera"};

        // Create a window that the user can resize.
        cv::namedWindow(window_name, cv::WINDOW_NORMAL);

        // Hold the current image retrieved from the camera.
        cv::Mat frame;

        // Count successfully retrieved frames.
        std::uint64_t frame_id{0};

        // Explain how to stop the application.
        std::cout << "Camera opened. Press Esc in the preview window to exit.\n";

        // add info for fps calculations
        std::uint64_t  fps_frame_count{0};
        constexpr float fps_duration{1.0f};
        std::chrono::steady_clock::time_point time_point_1 = std::chrono::steady_clock::now();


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
            print_capture_format(camera, frame);
            print_frame_details(frame);
            }

            // Display the current frame in the preview window.
            cv::imshow(window_name, frame);

            // Print image information occasionally to avoid flooding the terminal.

            /*
            if (frame_id % 30 == 0) {
                std::cout << "Frame: " << frame_id
                          //<< " | Width: " << frame.cols
                         // << " | Height: " << frame.rows
                          << '\n';
            }
            */

            // Process window events and briefly wait for keyboard input.
            // This is necessary for the preview window to remain responsive.

            const int key = cv::waitKey(1);

            fps_frame_count++;

            // add fps calculation here
            std::chrono::steady_clock::time_point time_point_2 = std::chrono::steady_clock::now();

            std::chrono::steady_clock::duration  time_difference_clock= time_point_2 - time_point_1;  // clock native duration type
            std::chrono::duration<double>  time_diff_sec{time_difference_clock};  // convert duartion to decimal value
            double elapsed_sec_dec= time_diff_sec.count(); // get the elapsed time in sec


            if ( elapsed_sec_dec >= fps_duration) {

               double fps= fps_frame_count/elapsed_sec_dec;

               std::cout<< "FPS : " << fps << "\n";
               std::cout<< "Frames recieved: " << fps_frame_count << "\n";
               std::cout<< "Duration in Sec: "<< elapsed_sec_dec << "\n\n";

               fps_frame_count=0;
               time_point_1= std::chrono::steady_clock::now();
            }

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