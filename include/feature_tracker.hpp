
#pragma once

#include <opencv2/core.hpp> 
#include <vector>


class feature_tracker {

    public:

    void detect_initial_features(cv::Mat& frame, std::vector<cv::Point2f>& target_hull); // detect initial corners for tracking
    void update_features_position(cv::Mat& next_frame); // update features position using next BGR frame 
    const std::vector<cv::Point2f>& retrieve_tracking_points();  // return corner positions of the current gray image


    private:

    cv::Mat prev_gray_image_; // keep previous gray image for optical flow
    std::vector<cv::Point2f> prev_points_; // keep positions of the corners in the previous image

};