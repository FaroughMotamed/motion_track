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


// To understand when to start and end writing to disk,
// we need a structure that has the deque of frames,
// and also start and end event flags to indicate event started or ended.
enum class recording_stage {
   start_event=0; // use this when motion starts. when motion starts, move the pre-motion buffer to record queue
   during_event;  // use this during motion and write the incoming frames to disk.
   end_event;     // use this when stop window is completed and stop the writer.
}

// structure that tells the video_writer to write the frames or not based on recording_stage.
// when motion starts and ends, the recording_stage_indicator tells the writer to start or end writing to disk
struct frame_batch_info {
   recording_stage   record_stage_indicator{}; // tells the video writer to starts or end the write.
   std::deque<Frame> frame_buffer{}; // batch of frames to be written.
   uint64_t event_id{0};
};


// Based on different object moving and event _active state,
// fill the frame_batch_info in order to pass it to the recorder in the next step.
void motion_recorder::append_to_record_buffer (Frame &frame, bool object_moving, double time_cap){

    // if object just started moving and event is not active
    // increment the event id, swap the pre_record_buffer_ to batch_info output
    // and make the active_event_ flag true

    // make an empty batch on every frame call, it is filled in this function call
    frame_batch_info  batch_info; 

    // object just started moving
    if (object_moving && !event_active_){
        event_active_ =true;
        event_id_ = event_id_ +1;

        // append the frame first
        pre_record_buffer_.push_back(std::move(frame));

        batch_info.record_stage_indicator = recording_stage::start_event;
        batch_info.event_id = event_id_;
        batch_info.frame_buffer = std::move(pre_record_buffer_);

        std::lock_guard<std::mutex> append_lock{write_append_mutex_};{
        recorder_buffer_.push(std::move(batch_info));
        }
    }

    // if moving and event active, move frame into buffer 
    // object already moving
    else if  (object_moving && event_active_){
        event_active_ =true;

        batch_info.record_stage_indicator = recording_stage::during_event;
        batch_info.event_id = event_id_;
        batch_info.frame_buffer.push_back(std::move(frame));

        std::lock_guard<std::mutex> append_lock{write_append_mutex_};{
        recorder_buffer_.push(std::move(batch_info));
        }
    }

    // if object stopped but evetn active, then check the time cap for stop window.
    // moving ended, chceck inside/outside stop window
    else if  (!object_moving && event_active_){

        double time_diff= std::chrono::duration<double> (std::chrono::steady_clock::now() - frame.received_at).count();
        if (time_diff > time_cap ){
            event_active_ =false;

            batch_info_.record_stage_indicator = recording_stage::end_event;
            batch_info.event_id = event_id_;
            // frames are empty

            //recorder_buffer_.push_back(std::move(batch_info_));
            std::lock_guard<std::mutex> append_lock{write_append_mutex_};{
            recorder_buffer_.push(std::move(batch_info));
            }
        }
        else if (time_diff <= time_cap) {
            event_active_ =true;

            batch_info.event_id = event_id_;
            batch_info.record_stage_indicator = recording_stage::during_event;
            batch_info.frame_buffer.push_back(std::move(frame));


            //recorder_buffer_.push_back(std::move(batch_info_));
            std::lock_guard<std::mutex> append_lock{write_append_mutex_};{
            recorder_buffer_.push(std::move(batch_info));
            }
        }
    }
}

/*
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

*/