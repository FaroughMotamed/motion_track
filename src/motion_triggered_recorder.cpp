#include <motion_triggered_recorder.hpp>
#include <opencv2/videoio.hpp> // camera frame
#include <mutex>
#include <condition_variable>
#include <iostream>
#include <deque>
#include <Frame.hpp>



void motion_recorder::prepend_frames(Frame &frame, double time_cap){

    // if buffer empty, push frame in
    if (pre_record_buffer_.empty()){
        pre_record_buffer_.push_back(std::move(frame));
    }
    else{
        // calculate time differenec between new frame and oldest frame (first frame) in the buffer
        // if less than time_cap, then insert at the front
        double time_diff_sec {};
        time_diff_sec = std::chrono::duration<double>(frame.received_at- pre_record_buffer_.front().received_at).count();
        std::cout << "time_diff_sec: " << time_diff_sec;
        if (time_diff_sec < time_cap) {
             pre_record_buffer_.push_back(std::move(frame));  
        }
        // if time diff is larger then time cap, then iterate over the older frames, 
        // remove frames before time cap and insert new frame at front
        else if (time_diff_sec >= time_cap)
        {

            while(!pre_record_buffer_.empty())
            {
                time_diff_sec = std::chrono::duration<double>(frame.received_at - pre_record_buffer_[0].received_at).count();
                if ( time_diff_sec >= time_cap )
                {
                    pre_record_buffer_.pop_front();
                }
                else
                {
                    pre_record_buffer_.push_back(frame);
                    break;  
                }

            }
        }
    }
}



void motion_recorder::append_to_record_buffer(Frame &frame){

    // Do these checks inside the main
    // This logic is not enough yet, it needs motion start flag, motion end flag and stop window duration
    
    // when motion is detected, first swap the buffers.
    // then append the new frame.
    // then video_writer at the same time starts writing frames to disk
    
    // --------------   this gets swapped on every record buffer
    std::lock_guard<std::mutex> append_lock{write_append_mutex_};

    // it is assumed the record buffer is empty after each recording ends 
    // since frames are popped out of it during the recording.

    // only if the record_buffer_ is empty, pre_record_buffer_ becomes empty after swap.
    // it is important to make the record_buffer_ empty when recording ends.  
    record_buffer_.swap(pre_record_buffer_); 

    // insert new frame to record_buffer during object movement
    record_buffer_.push_back(std::move(frame));
}


void motion_recorder::video_writer(int fps){

    // write frames until the stop window is completed.
    const int codec = cv::VideoWriter::fourcc('M', 'J', 'P', 'G');

    const bool opened = writer.open(
        "recording/recording.avi",    // Output filename.
        codec,                        // Encoding format.
        fps,                          // Playback frame rate.
        cv::Size{640, 480},           // Frame width and height.
        true                          // Color frames.
    );

    if (!opened)
    {
        std::cerr << "Could not open the recording file.\n";
        return;
    }

    while(!record_buffer_.empty())
    {
        std::lock_guard<std::mutex>  record_lock{write_append_mutex_};
        {
        Frame front_frame= record_buffer_.front();
        record_buffer_.pop_front();
        };

        writer.write(front_frame.image);
    }
    
}


// frame buffer before motion. use swap to add the frames to the recordign buffer
/*
std::deque<Frame> pre_record_buffer_;
std::deque<Frame> record_buffer_;
std::atomic<bool> write_ready_{false};
std::mutex write_append_mutex_;
cv::VideoWriter writer;
*/