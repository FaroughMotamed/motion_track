#include <camera_source.hpp>
#include <chrono>


 
bool camera_source::open(int camera_index=0){

    close();
    const int backend= cv::CAPDSHOW; //windows frame type
    bool opened = camera_.open(camera_index, backend);

    if (opened){

        frame_num_=0;
        return true;
    }
    else{
        return false
    }
}


bool camera_source::read(Frame* output_frame_sturct){

   *output_frame_sturct = Frame{}; // init the Frame struct to be empty at start to avoid mixing with other frames.

   if (!camera_.isOpen()){
    return false;
   }

   cv::Mat frame_captured;
   if (!camera_.read(frame_captured)){
    return false;
    }

   if (frame_captured.empty()){
    retun false;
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


