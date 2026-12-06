

#include <movement_estimator.hpp>
#include <opencv2/core.hpp> 
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <cmath>


motion_result movement_estimator::movement_direction(std::vector<cv::Point2f> &points){

    motion_result result{};

    // reject invalid points on a line
    if (points.size()< 3) {
        reset();
        return result;
    }

    // calculate new convex hull. new poits obtained from optical flow
    std::vector<cv::Point2f> hull;
    if (points.size() >= 3) {
            cv::convexHull(points, hull);
        }
    
    // the hull is invalid if it has less than 3 points
    if (hull.size()< 3){
        reset();
        return result;
    }


    // Get the area and (x,y) center using first moments.
    cv::Moments hull_first_moment= cv::moments(hull);

    // check to make sure area is not negligible
    if (hull_first_moment.m00 < 1) {
        std::cout << " Area is too small, direction did not update " << std::endl;
        reset();
        return result;
    }

    // calculate (x,y) center
    result.center.x= static_cast<int>(hull_first_moment.m10/hull_first_moment.m00);
    result.center.y= static_cast<int>(hull_first_moment.m01/hull_first_moment.m00);

    if (!first_point_init_){
        first_point_init_=true;
        prev_center_ = result.center;
        return result;
    }

    // check movement direction only if it is not the first point
    constexpr int min_pix_threshold {1}; // reject noise in pixel movements

    if (abs( result.center.x - prev_center_.x) < min_pix_threshold &&
        abs( result.center.y - prev_center_.y) < min_pix_threshold )
        {
            //std::cout << " Movement less than threshold " << std::endl;

            // update center 
            prev_center_ = result.center;
            return result;
        }

    // calculate movement direction
    if ( result.center.x - prev_center_.x  >  min_pix_threshold ) {result.horizental_dirc=horizental_direction::right; /*std::cout << "MOVED RIGHT" << std::endl;*/};
    if ( result.center.x - prev_center_.x  <- min_pix_threshold ) {result.horizental_dirc=horizental_direction::left; /*std::cout << "MOVED LEFT" << std::endl;*/};
    if ( result.center.y - prev_center_.y  >  min_pix_threshold ) {result.vertical_dirc=vertical_direction::bottom; /*std::cout << "MOVED BOTTOM" << std::endl;*/};
    if ( result.center.y - prev_center_.y  <- min_pix_threshold ) {result.vertical_dirc=vertical_direction::top; /*std::cout << "MOVED TOP" << std::endl;*/};
    

    // update center 
    prev_center_ = result.center;

    return result;

}


void movement_estimator::reset(){

    // Forget the previous target's measurement.
    first_point_init_ =false;
    prev_center_ = {0,0};


}