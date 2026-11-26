#pragma once

#include <opencv2/core.hpp> // Provides cv::Mat.

// Draw an integer FPS label directly onto the supplied image.
void draw_fps(cv::Mat& image, float fps);