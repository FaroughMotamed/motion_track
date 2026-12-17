#include <opencv2/videoio.hpp> // camera frame
#include <deque>
#include <Frame.hpp>
#include <atomic>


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



// make pre-record buffer first
class motion_recorder{

public:
   // use this method to prepend frames with a time threshold. 
   // use a float interval like 1 sec.
   void prepend_frames(Frame &frame, double time_cap);
   void append_to_record_buffer(Frame& frame);

   // stop_window_duration means when motion stops, 
   // still record frames for an interval to capture the full motion like 0.5 sec
   void video_writer(Frame &frame, int fps);
   //bool stop_record(bool motion_detected, int stop_window_duration);

private:
   // frame buffer before motion. use swap to add the frames to the recordign buffer
   std::deque<Frame> pre_record_buffer_;
   std::deque<Frame> record_buffer_;
   std::atomic<bool> write_ready_{false};
   std::mutex write_append_mutex_;
   cv::VideoWriter writer;s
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