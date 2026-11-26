
#include <opencv2/core.hpp> // Provides cv::Mat.
#include <image_overlay.hpp>
#include <opencv2/imgproc.hpp> // Provides putText.
#include <string>             // Provides string and to_string.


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







