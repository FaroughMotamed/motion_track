#pragma once

#include <opencv2/core.hpp> // Provides cv::Mat.
#include <vector>


// draw detected points on a frame.
cv::Mat draw_tracking_points(cv::Mat& image,  std::vector<cv::Point2f>& points_vec);

// Draw an integer FPS label directly onto the supplied image.
void draw_fps(cv::Mat& image, float fps);