
#include <opencv2/highgui.hpp>     //  preview-window functions.
#include <iostream>  
#include <camera_source.hpp>     //  camera_source and Frame.
#include <feature_detection.hpp>   // Declares draw_detected_corners().
#include <Frame.hpp>    
#include <fps_counter.hpp>               //  error messages.
#include <opencv2/imgproc.hpp> // Provides putText.
#include <opencv2/highgui.hpp>
#include <image_overlay.hpp>
#include <feature_tracker.hpp>
#include <target_selection.hpp>
#include <movement_estimator.hpp>




int main(){

camera_source cam_src;
movement_estimator  move_estimator;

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
feature_tracker tracker;
bool reset_tracking{true};

std::string window_title=" Motion Track Demo";
cv::namedWindow(window_title, cv::WINDOW_NORMAL);


while (true){

        if (! cam_src.read(&frame) ){
            exit_code =1;
        break;
        }

        // cv::Mat gray_image; // gray image for corner detection and optical flow
        // cv::Mat display_image = draw_detected_corners(frame.image, gray_image); // detect corners without modifying the original frame

        if (!reset_tracking){
            tracker.update_features_position(frame.image);
        }
        else {

            std::vector<cv::Point> computed_hull= select_target_hull(frame.image);
            tracker.detect_initial_features(frame.image, computed_hull);    // Detect the corners, 
                                                                            // give gray image to tracker.prev_gray_image_, 
                                                                            // calc corners,
                                                                            // give them to tracker.prev_points_
            reset_tracking = false;
        }


        std::vector<cv::Point2f> detected_corners = tracker.retrieve_tracking_points(); 
        motion_result move_result= move_estimator.movement_direction(detected_corners);
        cv::Mat display_image= draw_tracking_points(frame.image, detected_corners); // plot tracking corners on the frame.
        draw_fps(display_image, latest_fps);         // Add FPS to the displayed frame
        draw_move_direction(display_image,detected_corners, move_result  ); // draw movement labels
        cv::imshow(window_title, display_image);     // show displayed frame

        // Process GUI events and check for Esc.
        int key = cv::waitKey(1);

        fps_calculator(time_p1, init_frame_counter, frame.num, latest_fps); // this function prints the FPS

        if (key=='r' || key =='R'){
            reset_tracking =true;
        }

        if (key == 27) {
            break;
        }
    
    }
    cam_src.close(); 
    cv::destroyAllWindows();

    return exit_code;


}




