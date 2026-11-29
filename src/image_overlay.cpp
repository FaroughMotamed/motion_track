
#include <opencv2/core.hpp> // Provides cv::Mat.
#include <image_overlay.hpp>
#include <opencv2/imgproc.hpp> // Provides putText.
#include <string>             // Provides string and to_string.
#include <cstdint>


void draw_fps(cv::Mat& image, float fps){

    int displayed_fps = static_cast<int>(fps); // cast to int

    std::string label = "FPS: " + std::to_string(displayed_fps); // make the string

    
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






