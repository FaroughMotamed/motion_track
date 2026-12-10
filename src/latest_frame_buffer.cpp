#include <latest_frame_buffer.hpp>
#include <mutex>
#include <utility>


// move the frame into class memeber variable frame_
void latest_frame_buffer::publish(Frame& input_frame){

    std::lock_guard<std::mutex>  lck_gard{mutex_};

    frame_= std::move(input_frame); // move input frame into member variable to keep it.
    frame_available_= true;

    return;
}

// publish frame into output_frame
 bool latest_frame_buffer::try_take(Frame& output_frame){

    std::lock_guard<std::mutex> lck_gard{mutex_};

    if (! frame_available_){
        return false;
    }

    output_frame = std::move(frame_);
    frame_available_ =false;

    return true;
 }




