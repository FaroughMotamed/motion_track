
#include <opencv2/highgui.hpp>     //  preview-window functions.
#include <opencv2/videoio.hpp> // camera frame
#include <iostream>  
#include <opencv2/imgproc.hpp>  // Provides putText.
#include <thread>
#include <stop_token>
#include <functional>

#include <camera_source.hpp>     //  camera_source and Frame.
#include <Frame.hpp>    
#include <fps_counter.hpp>      //  error messages.
#include <image_overlay.hpp>
#include <feature_tracker.hpp>
#include <target_selection.hpp>
#include "motion_triggered_recorder.hpp"
#include <movement_estimator.hpp>
#include <frame_aquisition.hpp>
#include <latest_frame_buffer.hpp>


int main(){

// first check USB camera exists in the Linux.
std::string camera_path = find_preferred_camera();
if (camera_path.empty())
{
    std::cerr << "No camera found. Exiting.\n";
    return 1;
}

camera_source cam_src;
latest_frame_buffer frame_buffer;
std::stop_source stop_source;
std::stop_token stop_token= stop_source.get_token();
std::atomic<bool> camera_connected_flag{false};
movement_estimator  move_estimator;
motion_recorder  movement_recorder;


// variables needed in the code
Frame frame{};
int exit_code =0;
std::chrono::steady_clock::time_point time_p1= std::chrono::steady_clock::now(); 
float latest_fps{0};
uint64_t init_frame_counter{0};
uint64_t processed_frame_counter{0};
feature_tracker tracker;
bool reset_tracking{true};

std::string window_title=" Motion Track Demo";


// this thread keeps trying to get camera frames and send them into frame_buffer;
std::thread aquisition_thread(frame_aquisition, 
                                std::ref(frame_buffer), 
                                std::ref(cam_src), 
                                stop_token ,
                                std::ref(camera_connected_flag), 
                                camera_path);

// start the video writer thread 
// the advantage of a thread is the ability to have multiple while loops running at the same time
std::thread video_wirter_thread(&motion_recorder::video_writer, std::ref(movement_recorder));

while (true){
       
        if (!camera_connected_flag.load() && frame.num<1){
            cv::Mat wait_first_image= create_waiting_first_image();
            cv::imshow(window_title, wait_first_image); //camera lost frame
        }
        // display camera lost if camera is disconnected after initial state where frame.num is greater than 1
        else if (!camera_connected_flag.load() && frame.num>=1){
            cv::Mat camera_lost_image= create_camera_lost_image();
            cv::imshow(window_title, camera_lost_image); //camera lost frame
        }
        else
        {
            bool frame_available = frame_buffer.try_take(frame);
            
            if (frame_available){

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
                    // reset init condition for FPS calculation
                    time_p1 = std::chrono::steady_clock::now();
                    init_frame_counter=0;
                    processed_frame_counter=0;
                    latest_fps=0;
                }
            

                std::vector<cv::Point2f> detected_corners = tracker.retrieve_tracking_points(); 
                motion_result move_result= move_estimator.movement_direction(detected_corners);
                cv::Mat display_image= draw_tracking_points(frame.image, detected_corners); // plot tracking corners on the frame.
                
                draw_move_direction(display_image,detected_corners, move_result  ); // draw movement labels

                bool object_moving{false};
                if ( move_result.horizental_dirc != horizental_direction::stationary ||
                move_result.vertical_dirc != vertical_direction::stationary ){
                    object_moving =true;
                }
                else{
                    object_moving =false;
                }


                ++processed_frame_counter;
                fps_calculator(time_p1, init_frame_counter, processed_frame_counter, latest_fps); // this function prints the FPS
                draw_fps(display_image, latest_fps);         // Add FPS to the displayed frame

                cv::imshow(window_title, display_image);     // show displayed frame

                frame.image= std::move(display_image);
                movement_recorder.append_to_record_buffer(frame, object_moving, 0.5);
            }

        };

        // Process GUI events and check for Esc.
        int key = cv::waitKey(1);

        if (key=='r' || key =='R'){
            reset_tracking =true;
        }

        if (key == 27) {
            stop_source.request_stop(); // stop the frame aquisiton thread
            movement_recorder.close_frame_queue(); // close the movement recoder
            break;
        }
    
    
    };

    // if we quit while loop, stop the threads.
    //stop_source.request_stop(); //  //cam_src.close() happens inside the aquisition_thread when stop requested
    aquisition_thread.join();
    video_wirter_thread.join();
    cv::destroyAllWindows();

    return exit_code;


}




