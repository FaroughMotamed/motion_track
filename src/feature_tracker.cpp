
#include <feature_tracker.hpp>
#include <opencv2/imgproc.hpp>        // grayscale conversion and corners
#include <opencv2/video/tracking.hpp> //  sparse optical flow
#include <utility> // std::move.



void feature_tracker::detect_initial_features (cv::Mat& image){
    // this function detect initial corners to be compared with the next frames.

    // cv::Mat gray_image; 
    cv::cvtColor(image, prev_gray_image_,  cv::COLOR_BGR2GRAY); // convert color image to gray for corner detection

    // configure the count, quality threshold, spacing, later make a global config header for this parameters
    constexpr float    quality_threshold{0.01f};
    constexpr uint8_t  min_distance{10};
    constexpr uint16_t max_corners{200};

    // detect initial corners
    cv::goodFeaturesToTrack(prev_gray_image_, prev_points_,  max_corners, quality_threshold,  min_distance ); 

}















