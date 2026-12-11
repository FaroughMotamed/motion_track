
#pragma once

#include <Frame.hpp>           // frame header
#include <opencv2/videoio.hpp> // camera frame
#include <cstdint>

std::string find_preferred_camera();

class camera_source {

public: 

    bool open(const std::string device_path);
    void close ();
    bool read(Frame* output);

private:

    uint64_t frame_num_{0};
    cv::VideoCapture camera_;

};