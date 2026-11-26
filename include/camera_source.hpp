
#pragma once

#include <Frame.hpp>           // frame header
#include <opencv2/videoio.hpp> // camera frame
#include <cstdint>


class camera_source {

public: 

    bool open (int camera_index =0);
    void close ();
    bool read(Frame* output);

private:

    uint64_t frame_num_{0};
    cv::VideoCapture camera_;

};