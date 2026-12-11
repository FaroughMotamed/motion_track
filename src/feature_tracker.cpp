
#include <feature_tracker.hpp>
#include <opencv2/imgproc.hpp>        // grayscale conversion and corners
#include <opencv2/video/tracking.hpp> //  sparse optical flow
#include <iostream>
#include <utility> // std::move.
#include <cstdint>


void  feature_tracker::detect_initial_features (cv::Mat& image,  std::vector<cv::Point>& target_hull){
    // this function detect initial corners to be compared with the next frames.

    // clear previous points
    prev_points_.clear();
    prev_gray_image_.release();

    if (target_hull.size() <3 ) {
        std::cout << " Can not initialze tracking, at least 3 points are needed";
        return ;
    };

    // cv::Mat gray_image; 
    cv::cvtColor(image, prev_gray_image_,  cv::COLOR_BGR2GRAY); // convert color image to gray for corner detection

    // generate a convex mask_hull based on the computed convex hull from mouse clicks.
    // Then apply the mask_hull to a fully black frame and use that frame as the final mask
    // for tracking points within the initial image.

    std::vector<cv::Point> mask_hull; // mask_hull with interger points.
    mask_hull.reserve(target_hull.size());

    // convert float points to integer points needed for masking
    for ( cv::Point2f  point : target_hull) {
        mask_hull.push_back(cv::Point{cvRound(point.x), cvRound(point.y)});
    }

    // apply the mask to a black frame and make a white convex hull on a black frame.
    cv::Mat mask= cv::Mat::zeros(image.size(),  CV_8UC1); // black one channel frame
    cv::fillConvexPoly(mask, mask_hull, 255); // apply a while convex hull on a black frame
                                              // The function updates the black frame with a white covex hull

    // configure the count, quality threshold, spacing, later make a global config header for this parameters
    constexpr float    quality_threshold{0.01f};
    constexpr uint8_t  min_distance{10};
    constexpr uint16_t max_corners{200};

    // detect initial corners
    cv::goodFeaturesToTrack(prev_gray_image_, prev_points_,  max_corners, quality_threshold,  min_distance, mask ); 

}


void feature_tracker::update_features_position (cv::Mat& image){

    // check that there is prev image and prev points
    if ( prev_gray_image_.empty() || prev_points_.empty() ){

        return;
    }

    cv::Mat current_gray_image; 
    cv::cvtColor(image, current_gray_image, cv::COLOR_BGR2GRAY); // convert new image to gray

    std::vector<cv::Point2f>  current_points;  // get coordianted of next points using optical flow
    std::vector<unsigned char> status_vec; // point tracked or not
    std::vector<float> error_vec; // tracking error estimates

    // track the detected corners in the new image
    cv::calcOpticalFlowPyrLK(prev_gray_image_,current_gray_image, prev_points_,  current_points, status_vec,   error_vec  );

    std::vector<cv::Point2f> valid_points;
    // Reject failed tracks and coordinates outside the image.
    for (uint64_t index=0; index<current_points.size(); index++){
        // std::cout << "status[index]: " << static_cast<int>(status_vec[index])<< std::endl;
        if ( 
             static_cast<int>(status_vec[index]) != 0  &&
             current_points[index].x   >=0 &&
             current_points[index].y   >=0 &&
             current_points[index].x   < (current_gray_image.cols) &&
             current_points[index].y   < (current_gray_image.rows) 
            )
             {
               // std::cout << "passed the if statement in update feature selection"  << std::endl;
               valid_points.push_back(current_points[index]);
             }
    }

    //std::cout << "current_points.size(): " << current_points.size();
    //std::cout << "Number of valid points: "   << valid_points.size() << std::endl;

    // transfer the valid points into the class variable for tracking
    prev_points_ = std::move(valid_points);

    // replace the previous gray image with new frame to update tracking
    prev_gray_image_ = current_gray_image ;

}

const std::vector< cv::Point2f>& feature_tracker::retrieve_tracking_points (){
    return prev_points_;
}















