#include <motion_triggered_recorder.hpp>
#include <opencv2/videoio.hpp> // camera frame
#include <mutex>
#include <condition_variable>
#include <iostream>
#include <deque>
#include <Frame.hpp>

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <filesystem>

namespace{
    std::string make_timestamp()
    {
        // Calendar time for filenames; steady_clock is for elapsed time.
        const std::chrono::system_clock::time_point now =
            std::chrono::system_clock::now();

        const std::time_t calendar_time =
            std::chrono::system_clock::to_time_t(now);

        // Convert to the computer's local date and time.
        std::tm local_time{};
        localtime_r(&calendar_time, &local_time);

        std::ostringstream text;

        text << std::put_time(
            &local_time, "%Y-%m-%d_%H-%M-%S");

        return text.str();
    }
}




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
        //std::cout << "time_diff_sec: " << time_diff_sec;
        if (time_diff_sec <= time_cap) {
             pre_record_buffer_.push_back(std::move(frame));  
        }
        // if time diff is larger then time cap, then first insert new frame at front
        // iterate over the older frames, remove frames before time cap 
        else if (time_diff_sec > time_cap)
        {
            // first append the incoming frame
            pre_record_buffer_.push_back(std::move(frame));

            // remove the old frames here
            while(!pre_record_buffer_.empty())
            {
                time_diff_sec = std::chrono::duration<double>(frame.received_at - pre_record_buffer_.front().received_at).count();
                if ( time_diff_sec > time_cap )
                {
                    pre_record_buffer_.pop_front();
                }
                else
                {
                    break;   // break when no frame is before the time cap
                }

            }
        }
    }
}



// Based on different object moving and event_active_ state,
// fill the frame_batch_info or pre_record_buffer_ in order to pass it to the recorder in the next step.
void motion_recorder::append_to_record_buffer (Frame &frame, bool object_moving, double time_cap){


    // if the object is not moving and there is no recording event, then add the frames to the pre_record_buffer_
    if (!object_moving && !event_active_){
        prepend_frames(frame, time_cap);
        return;
    };

    // if object just started moving and event is not active
    // increment the event id, swap the pre_record_buffer_ to batch_info output
    // and make the active_event_ flag true

    // make an empty batch on every frame call, it is filled in this function call
    frame_batch_info  batch_info; 

    // Define the condition variable here to wake the video writer when a frame batch is pushed into recorder_buffer

    if (object_moving){
       last_motion_time_ = std::chrono::steady_clock::now();
    };

    // object just started moving
    if (object_moving && !event_active_){
        event_active_ =true;
        event_id_ = event_id_ +1;

        // append the current frame first
        pre_record_buffer_.push_back(std::move(frame));

        batch_info.record_stage_indicator = recording_stage::start_event;
        batch_info.event_id = event_id_;
        batch_info.frame_buffer = std::move(pre_record_buffer_);

        {
        std::lock_guard<std::mutex> write_append_lock{write_append_mutex_};
        recorder_buffer_.push(std::move(batch_info));
        }
        cv_frame_writer_.notify_one();
    }

    // if moving and event active, move frame into buffer 
    // object already moving
    else if  (object_moving && event_active_){
        event_active_ =true;

        batch_info.record_stage_indicator = recording_stage::during_event;
        batch_info.event_id = event_id_;
        batch_info.frame_buffer.push_back(std::move(frame));

        {
        std::lock_guard<std::mutex> append_lock{write_append_mutex_};
        recorder_buffer_.push(std::move(batch_info));
        }
        cv_frame_writer_.notify_one();
    }

    // if object stopped but evetn active, then check the time cap for stop window.
    // moving ended, chceck inside/outside stop window
    else if  (!object_moving && event_active_){

        double time_diff= std::chrono::duration<double> (std::chrono::steady_clock::now() - last_motion_time_).count();
        if (time_diff > time_cap ){
            event_active_ =false;

            batch_info.record_stage_indicator = recording_stage::end_event;
            batch_info.event_id = event_id_;
            // frames are empty

            //recorder_buffer_.push_back(std::move(batch_info_));
            {
            std::lock_guard<std::mutex> append_lock{write_append_mutex_};
            recorder_buffer_.push(std::move(batch_info));
            }
            cv_frame_writer_.notify_one();
        }
        else if (time_diff <= time_cap) {
            event_active_ =true;

            batch_info.event_id = event_id_;
            batch_info.record_stage_indicator = recording_stage::during_event;
            batch_info.frame_buffer.push_back(std::move(frame));


            //recorder_buffer_.push_back(std::move(batch_info_));
            {
            std::lock_guard<std::mutex> append_lock{write_append_mutex_};
            recorder_buffer_.push(std::move(batch_info));
            }
            cv_frame_writer_.notify_one();
        }
    }
}

// writer thread runs the video_writer method. video_writer writes the frames to the disk.
// we don't want the video_writer method to run all the time in a while loop wasting resources.
// The append_to_record_buffer method should inform the video_writer method to process the frame_batch
// when it is getting pushed into the recorder_buffer_.
void motion_recorder::video_writer(){

    // make an empty batch to get the frame batch from the recorder_buffer
    frame_batch_info  batch_info{}; 

    std::error_code error;
    std::filesystem::create_directories("recording", error);
    if (error)
    {
        std::cerr << "Cannot create recording directory: " << error.message() << '\n';
        return;
    }

    while(true)
    {
        // loop stops here until it gets notified by the append_to_record_buffer method
        {
            std::unique_lock<std::mutex> write_lock(write_append_mutex_);
            cv_frame_writer_.wait(write_lock, [this]() {return frame_queue_closed_ || ! (this->recorder_buffer_.empty()); }  );

        // if there is no prnding frame and queue is closed, then break.
        // if queue is not empty and we recieve a closure command, then continue writing the remaining frames.
        if ( recorder_buffer_.empty() && frame_queue_closed_ ){
            break;
        }

            batch_info =  std::move(recorder_buffer_.front()) ;
            recorder_buffer_.pop();
        }; // unlock the mutex here.
          
        // check frame batch conditions and write to disk
        // the frame batch includes a deque of frames
        if ( batch_info.record_stage_indicator == recording_stage::start_event ){

                // write frames until the stop window is completed.
                int codec = cv::VideoWriter::fourcc('M', 'J', 'P', 'G');
                std::string file_path_name= "recording/"+make_timestamp()+"_event_"+std::to_string(batch_info.event_id)+".avi";

                bool opened = writer_.open(
                    file_path_name,               // Output filename.
                    codec,                        // Encoding format.
                    30,                           // Playback frame rate.
                    cv::Size{640, 480},           // Frame width and height.
                    true                          // Color frames.
                );

                if (!opened)
                {
                    std::cerr << "Could not open the recording file.\n";
                    return;
                }

                while (!batch_info.frame_buffer.empty() ){

                        Frame frame= batch_info.frame_buffer.front();
                        batch_info.frame_buffer.pop_front();
                        writer_.write(frame.image);
                }
        }

        else if ( batch_info.record_stage_indicator == recording_stage::during_event ){
            while (!batch_info.frame_buffer.empty() ){

                      Frame frame= batch_info.frame_buffer.front();
                      batch_info.frame_buffer.pop_front();
                      writer_.write(frame.image);
            }
        }

        else if ( batch_info.record_stage_indicator == recording_stage::end_event ){
            writer_.release();
        }
    }
    writer_.release(); //close the writer when break happens in loop
    
}


// close the queue and notify the writer thread to complete the write to disk
void motion_recorder::close_frame_queue(){

    {
    std::lock_guard<std::mutex>  lock(write_append_mutex_);
    frame_queue_closed_ = true;
    };

    // notify the writer thread to complete the write to disk
    cv_frame_writer_.notify_one(); 
}


