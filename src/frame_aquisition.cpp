
#include <frame_aquisition.hpp>
#include <camera_source.hpp>
#include <Frame.hpp>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <stop_token>
#include <iostream>
#include <atomic>


// the idea is to use this ufnction inside a thread and try taking a frame every 1 second until the camera connects.
// If there is a frame,  publish it to the latest_frame_buffer so that processing thread takes it. the publish has thread locking.
// if there is no frame, keep trying every 1 second

//  Also the function handles thread shutdown using stop_token.
//  stop token is activated if the user presses ESC on the keyboard.

#include <filesystem>
#include <string>
#include <system_error>



void frame_aquisition ( latest_frame_buffer& frame_buffer, 
                        camera_source& cam_src, 
                        std::stop_token stop_token, 
                        std::atomic<bool> & camera_connected_flag,
                        std::string camera_path ){

   
    bool camera_opened = cam_src.open(camera_path);
    bool frame_arrived{false};
    Frame input_frame{}; // frame image, time and number go into this sturct

    // variables needed to manage thread shutdown through stop token
    std::condition_variable_any  cv_any; // needed to manage the stop token shutdown
    std::mutex mutex;

    // loop  exits only if user presses ESC, 
    // otherwise keeps trying to read frames every 1 sec
    while (!stop_token.stop_requested())
    {
        if (camera_opened)
        {
            frame_arrived = cam_src.read(&input_frame);
            if (frame_arrived)  {
                camera_connected_flag=true;
                frame_buffer.publish(input_frame);
            };
        }

        if (! camera_opened || ! frame_arrived )
        {
            camera_connected_flag=false;
            cam_src.close();
            std::unique_lock<std::mutex> unq_lock{mutex};
            // this wait will wake if user presses ESC, and locks.
            // If  ESC is nor pressed, it waits for 1 sec, then wakes and locks.
            cv_any.wait_for(unq_lock, stop_token, std::chrono::seconds(1), [](){return false; });

            // exit loop only if ESC is pressed
            if (stop_token.stop_requested()){
                break;
            }
            camera_opened = cam_src.open(camera_path);



        };
    };

    cam_src.close(); // close camera is user presses ESC

};





