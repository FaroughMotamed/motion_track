#pragma once

#include "Frame.hpp"

#include <opencv2/videoio.hpp>
#include <chrono>
#include <cstdint>
#include <deque>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <utility>

/*
The idea is to record video when the object moves. 
Video recording will happen in a separate thread and does not block the main thread.
Main thread only insert frames into a buffer when motion is detected.

This is the dequence of events that need to happen: 
1. Record 2 sec video in a buffer to preprend to the moving frames when motion is detected.
2. move the detected frames into a buffer as long as the object is moving.
3. use a minimum threashold to detect object movement and stopping.
4. After object is stopped, still record for a short duration like 1 sec to record the stopping too.
5. check the feasibility of resumming the recording if the object moves again withing the stop window
*/

/*
1. Define a video buffer that will be used by the video writer to write the frames to the disk.
   This buffer includes all the frames before the movement is detected and after movement is stopped. 
2. Make another buffer that will hold the frames before movement is detected.
3. Take the annotated frames from the main thread and insert them into the preprend buffer.
4. Once movement is detected, move the preprend buffer into the write buffer and start inserting new frames
   into the write buffer until the stop window is completed.
5. The video write thread, takes the frames from the writer buffer and write them into the disk.
*/

// if the object been moving for a long time,  a recording event might take a long time
//  and writing to disk might take longer time since recording is slow. At the same tims, a new motion might start.
// At all these times, the record_buffer is not empty. If we wait for a record buffer to become empty
// then record a new motion, then the frames of the new motion are lost. 
// We need to separate each motion into batches and queue the batches into a recording buffer. 
// Then the record buffer would record each batch based on start and end flags or IDs.



// To understand when to start and end writing to disk,
// we need a structure that has the deque of frames,
// and also start and end event flags to indicate event started or ended.
enum class recording_stage {
   start_event=0, // use this when motion starts. when motion starts, move the pre-motion buffer to record queue
   during_event,  // use this during motion and write the incoming frames to disk.
   end_event     // use this when stop window is completed and stop the writer.
};

// structure that tells the video_writer to write the frames or not based on recording_stage.
// when motion starts and ends, the recording_stage_indicator tells the writer to start or end writing to disk
struct frame_batch_info {
   recording_stage   record_stage_indicator{}; // tells the video writer to starts or end the write.
   std::deque<Frame> frame_buffer{}; // batch of frames to be written.
   uint64_t event_id{0};
};


class motion_recorder{

public:
   // use this method to prepend frames to pre_record_buffer_ with a time cap. frames older than cap are removed.
   // use a float time cap like 1 sec.
   void prepend_frames(Frame &frame, double time_cap);

   // when motion started, append each frame as a batch to the recorder_buffer_
   void append_to_record_buffer (Frame &frame, bool object_moving, double time_cap);

   void video_writer(int fps);
  

private:
   // frame buffer before motion. use swap to add the frames to the recordign buffer
   std::deque<Frame> pre_record_buffer_;
   std::queue<frame_batch_info> recorder_buffer_;
   cv::VideoWriter writer_;
   bool event_active_{false};
   uint64_t event_id_{0};
   std::chrono::steady_clock::time_point last_motion_time_{};
   std::condition_variable  cv_frame_writer_;
   std::mutex write_append_mutex_;
};



// 2. Define a video buffer for video duarion before motion starts.
/*
class prepend_timed_buffer{

public:
    void append_frame_circular_timed(Frame &Frame);

private:
    std::deque<Frame> buffer_;
};
*/