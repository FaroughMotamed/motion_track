#include <camera_source.hpp>
#include <chrono>
#include <iostream>
#include <filesystem>


std::string find_preferred_camera()
    {
        std::error_code error;

        if (std::filesystem::exists("/dev/video2", error))
        {
            return "/dev/video2";
        }

        error.clear();

        if (std::filesystem::exists("/dev/video0", error))
        {
            return "/dev/video0";
        }

        // Neither camera is available.
        return {};
    }



bool camera_source::open(const std::string device_path){

    close();
    const int backend= cv::CAP_V4L2; //windows camera capture backend
    bool opened = camera_.open(device_path, backend);

    if (opened){

        camera_.set(cv::CAP_PROP_FRAME_WIDTH, 640);
        camera_.set(cv::CAP_PROP_FRAME_HEIGHT, 480);

        // Request 30 frames per second.
        // bool fps_accepted = camera_.set(cv::CAP_PROP_FPS, 30.0);

        // Print whether the backend accepted the request.
        // std::cout << "30 FPS request accepted: " << (fps_accepted ? "yes" : "no") << '\n';

        // Print the nominal FPS reported by the backend.
        // std::cout << "Reported camera FPS: " << camera_.get(cv::CAP_PROP_FPS) << '\n';

        frame_num_=0;
        return true;
    }
    else{
        return false;
    }
}


bool camera_source::read(Frame* output_frame_sturct){

   *output_frame_sturct = Frame{}; // init the Frame struct to be empty at start to avoid mixing with other frames.

   if (!camera_.isOpened()){
    return false;
   }

   cv::Mat frame_captured;
   if (!camera_.read(frame_captured)){
    return false;
    }

   if (frame_captured.empty()){
    return false;
   }

   // fill the output frame structure
   output_frame_sturct-> image= frame_captured.clone(); //make an indepdendent copy of the frame.
   output_frame_sturct-> received_at= std::chrono::steady_clock::now();
   frame_num_ = frame_num_+1;
   output_frame_sturct-> num = frame_num_;

   return true;

}

void camera_source::close(){
    camera_.release();
}


