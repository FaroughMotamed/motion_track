#pragma once


#include <opencv2/core.hpp> // Provides cv::Mat.
#include <chrono>   // Provides monotonic timestamps.
#include <cstdint>  // provide fixed-width integer



struct Frame {

cv::Mat  image;  
uint64_t num{0};  // frame number
std::chrono::steady_clock::time_point received_at{}; // frame arrival time

};





