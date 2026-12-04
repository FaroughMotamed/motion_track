#pragma once

#include <opencv2/core.hpp> 
#include <vector>

// the idea of motion estimator is to calculate the center of the convex hull
// and compare the center across frames to detect the motion diretion in x,y coordiantes.
// Then display the center and display the up/down/left/right motion direction in image_overlay.cpp

/*
0. 
1. Calculate center of convex hull in each frame using first moment of the convex hull
2. Compare center to the previous frame. Calculate motion direction from pixel difference 
3. Return horizental and vertaical direction using enum
*/

enum class horizental_direction{
    stationary=0,
    left,
    right
};

enum class vertical_direction{
    stationary=0,
    top,
    bottom
};

struct motion_result{

horizental_direction horizental_dirc{horizental_direction::stationary};
vertical_direction vertical_dirc{vertical_direction::stationary};

cv::Point2f center{0,0};

};



class movement_estimator {

public:
   motion_result movement_direction(std::vector<cv::Point2f>& convex_hull);
   void reset();

private:
    cv::Point2f prev_center_{0,0};
    bool first_point_init_{false};
};









