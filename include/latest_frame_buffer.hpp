#pragma once

#include "Frame.hpp"
#include <mutex>

class latest_frame_buffer {

    public: 
        void publish(Frame& input_frame);   // move the frame into class memeber variable frame_
        bool try_take(Frame& output_frame); // publish frame into output_frame

    private:
        Frame frame_{};
        std::mutex mutex_{};
        bool frame_available_{false};

};
