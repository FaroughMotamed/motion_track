
#include <opencv2/highgui.hpp>     //  preview-window functions.
#include <iostream>  
#include <camera_source.hpp>     //  camera_source and Frame.
#include <feature_detection.hpp>   // Declares draw_detected_corners().
#include <Frame.hpp>    
#include <fps_counter.hpp>               //  error messages.
#include <opencv2/imgproc.hpp> // Provides putText.
#include <image_overlay.hpp>


int main(){

camera_source cam_src;

if (!cam_src.open(0)){
    std::cerr << " Could not open camera " << std::endl;
    return 1;
}

// nitial frame info needed in the code
Frame frame{};
int exit_code =0;
std::chrono::steady_clock::time_point time_p1= std::chrono::steady_clock::now(); 
float latest_fps{0};
uint64_t init_frame_counter{0};


std::string window_title=" Motion Track Demo";
cv::namedWindow(window_title, cv::WINDOW_NORMAL);


while (true){

        if (! cam_src.read(&frame) ){
            exit_code =1;
        break;
        }

        cv::Mat gray_image; // gray image for corner detection and optical flow
        cv::Mat display_image = draw_detected_corners(frame.image, gray_image); // detect corners without modifying the original frame
        draw_fps(display_image, latest_fps);         // Add FPS to the displayed frame
        cv::imshow(window_title, display_image);

        // Process GUI events and check for Esc.
        int key = cv::waitKey(1);

        fps_calculator(time_p1, init_frame_counter, frame.num, latest_fps); // this function prints the FPS

        if (key == 27) {
            break;
        }
    
    }
    cam_src.close(); 
    cv::destroyAllWindows();

    return exit_code;





}




