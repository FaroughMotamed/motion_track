#pragma once

#include <opencv2/core.hpp>
#include <vector>


std::vector<cv::Point2f> select_target_hull(cv::Mat& image);
