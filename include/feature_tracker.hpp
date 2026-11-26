
#pragma once

#include <opencv2/core.hpp> 
#include <vector>



class feature_tracker {

    public:

    void detect_initial_feature(cv::Mat& frame); // detect initial corners for tracking
    void update_feature_position(cv::Mat& next_frame); // update features position using next BGR frame 
    std::vector<cv::Point2f> points();  // corner positions of the current gramy image


    private:

    cv::Mat prev_gray_image_; // keep previous gray image for optical flow
    std::vector<cv::Point2f> prev_points_; // keep positions of the corners in the previous image

}