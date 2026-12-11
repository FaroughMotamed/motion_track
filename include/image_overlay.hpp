#pragma once

#include <opencv2/core.hpp> // Provides cv::Mat.
#include <vector>
#include <movement_estimator.hpp>

cv::Mat create_camera_lost_image();
cv::Mat create_waiting_first_image();

// draw detected points on a frame.
cv::Mat draw_tracking_points(cv::Mat& image,  std::vector<cv::Point2f>& points_vec);

// Draw an integer FPS label directly onto the supplied image.
void draw_fps(cv::Mat& image, float fps);

// Draw the center and the movement direction on the image
void draw_move_direction (cv::Mat& image, std::vector<cv::Point2f>& points, motion_result & move_result);

