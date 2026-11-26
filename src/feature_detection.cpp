
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>   // conversion, detection, and drawing.
#include <feature_detection.hpp>
#include <vector>
#include <cstdint>


cv::Mat draw_detected_corners( cv::Mat& image, cv::Mat& gray_image){

    //cv::Mat gray_image; 
    cv::cvtColor(image, gray_image,  cv::COLOR_BGR2GRAY); // convert color image to gray for corner detection

    std::vector<cv::Point2f> corners;

    // configure the count, quality threshold, spacing
    constexpr float    quality_threshold{0.01f};
    constexpr uint8_t  min_distance{10};
    constexpr uint16_t max_corners{200};

    // detect corners
    cv::goodFeaturesToTrack(gray_image, corners,  max_corners, quality_threshold,  min_distance );

    cv::Mat display_image = image.clone(); // make indepdent iamge

    // convert float point to integers.
    for (cv::Point2f  corner: corners  ) {
        cv::Point corner_coordinates{cvRound(corner.x), cvRound(corner.y) };

        cv::circle( display_image,  corner, 3, cv::Scalar{0, 255, 0}, cv::FILLED,  cv::LINE_AA ); // add the corners to the original image
    }

    return display_image;

}












