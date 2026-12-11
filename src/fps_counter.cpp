#include <cstdint>
#include <chrono>
#include <iostream>

void fps_calculator(std::chrono::steady_clock::time_point &time_p1, 
                      uint64_t &frame_num_init, 
                      uint64_t &frame_num_last, 
                      float& latest_fps){


std::chrono::steady_clock::time_point  now_time = std::chrono::steady_clock::now();   //current time
std::chrono::steady_clock::duration  time_difference_clock= now_time - time_p1;  // clock native duration type
std::chrono::duration<float>  time_diff_sec{time_difference_clock};  // convert duartion to decimal value
float elapsed_sec = time_diff_sec.count(); // get the elapsed time in sec

 if (elapsed_sec  >= 1.0f){

    latest_fps= static_cast<float>(frame_num_last-frame_num_init)/elapsed_sec;
    frame_num_init = frame_num_last;
    time_p1=now_time;

    // std::cout<< "FPS : " << static_cast<int>(latest_fps) << "\n";
    //std::cout<< "Frames recieved: " << frame_num_last << "\n";
    //std::cout<< "Duration in Sec: "<< elapsed_sec << "\n\n";
    }

};

