
#include <opencv2/core.hpp>       // Provides cv::Mat.
#include <image_overlay.hpp>
#include <opencv2/imgproc.hpp>    // Provides putText.
#include <movement_estimator.hpp> //provides struct, enum types
#include <string>                 // Provides string and to_string.
#include <cstdint>
#include <iostream>

cv::Mat create_camera_lost_image()
{
    // Create a black, three-channel image.
    cv::Mat image(
        480,
        640,
        CV_8UC3,
        cv::Scalar{0, 0, 0});

    // Draw the status message.
    cv::putText(
        image,
        "Camera is lost",
        cv::Point{210, 100},
        cv::FONT_HERSHEY_SIMPLEX,
        0.8,
        cv::Scalar{0, 0, 255},
        2,
        cv::LINE_AA);

    // Return the image by value.
    return image;
}

cv::Mat create_waiting_first_image(){
    // Create a black, three-channel image.
    cv::Mat image(
        480,
        640,
        CV_8UC3,
        cv::Scalar{0, 0, 0});

    // Draw the status message.
    cv::putText(
        image,
        "Waiting for first frame",
        cv::Point{180, 100},
        cv::FONT_HERSHEY_SIMPLEX,
        0.8,
        cv::Scalar{0, 255, 0},
        2,
        cv::LINE_AA);

    // Return the image by value.
    return image;
}


void draw_fps(cv::Mat& image, float fps){

    int displayed_fps = static_cast<int>(fps); // cast to int
    std::string label{};

    if (displayed_fps <=1){
         label = "FPS: --";
    }
    else{
         label = "FPS: " + std::to_string(displayed_fps); // make the string
    };

    
    // Draw a black outline for readability.
    cv::putText(
        image, label, cv::Point{15, 35},
        cv::FONT_HERSHEY_COMPLEX, 0.8,
        cv::Scalar{0, 0, 0}, 4, cv::LINE_AA
    );
    

    // Draw green text over the outline.
    cv::putText(
        image, label, cv::Point{15, 35},
        cv::FONT_HERSHEY_COMPLEX, 0.8,
        cv::Scalar{255, 255, 0}, 2, cv::LINE_AA
    );

}


// Draw detected points on a frame.
cv::Mat draw_tracking_points(cv::Mat& image,  std::vector<cv::Point2f>& points_vec){

    cv::Mat display_image = image.clone(); // make indepdent image

    // convert float point to integers and add them to image
    for (cv::Point2f  corner: points_vec  ) {
        cv::Point corner_coordinates{cvRound(corner.x), cvRound(corner.y) };

        cv::circle( display_image,  corner, 3, cv::Scalar{0, 255, 0}, cv::FILLED,  cv::LINE_AA ); // add the corners to the original image
    }

    return display_image;

}

namespace{

 void draw_lable(cv::Mat & img, std::string  str, cv::Rect bounds){


    // Measure the label for accurate placement.
    constexpr double font_scale{0.6};
    //constexpr int gap{12};
    int baseline{0};
    cv::Point plot_coordinates{};

    const cv::Size text_size = cv::getTextSize(
        str,
        cv::FONT_HERSHEY_DUPLEX,
        font_scale,
        1,
        &baseline);
    
    // Calculate excat coordiantes for text placement
    if (str == "TOP") {
        int x = bounds.x + bounds.width/2 -  text_size.width/2;
        int y = bounds.y - text_size.height;
        plot_coordinates = cv::Point{x,y};
    }

    if (str == "BOTTOM") {
        int x = bounds.x + bounds.width/2 - text_size.width/2;
        int y = bounds.y + bounds.height + text_size.height;
        plot_coordinates = cv::Point{x,y};
    }

    if (str == "LEFT") {
        int x = bounds.x  -  text_size.width;
        int y = bounds.y + bounds.height/2 - text_size.height;
        plot_coordinates = cv::Point{x,y};

    }

    if (str == "RIGHT") {
        int x = bounds.x  + bounds.width ;
        int y = bounds.y + bounds.height/2 - text_size.height/2;
        plot_coordinates = cv::Point{x,y};
    }


    // Draw a dark outline for contrast.
    cv::putText(
        img, str, plot_coordinates,
        cv::FONT_HERSHEY_DUPLEX, font_scale,
        cv::Scalar{0, 0, 0}, 3, cv::LINE_AA
    );

    // Draw yellow text over the outline.
    cv::putText(
        img, str, plot_coordinates,
        cv::FONT_HERSHEY_DUPLEX, font_scale,
        cv::Scalar{0, 0, 255}, 1, cv::LINE_AA
    );
    }

}




void draw_move_direction (cv::Mat& image, std::vector<cv::Point2f>& points, motion_result & move_result){

    // create the rectangle surrounding the object to 
    // draw direction tags around it
    std::vector<cv::Point2f> hull;
     cv::Rect bounds{};
    if (points.size() >= 3) {
        cv::convexHull(points, hull);
        bounds = cv::boundingRect(hull); // it returns:  x, y, width, height
        }

    if (move_result.vertical_dirc == vertical_direction::top){
         draw_lable(image, "TOP", bounds);
    }
    else if(move_result.vertical_dirc == vertical_direction::bottom){
         draw_lable(image, "BOTTOM", bounds);
    }

    if (move_result.horizental_dirc == horizental_direction::left){
         draw_lable(image, "LEFT", bounds);
    }
    else if(move_result.horizental_dirc == horizental_direction::right){
         draw_lable(image, "RIGHT", bounds);
    }

}




