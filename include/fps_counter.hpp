#pragma once

#include <cstdint>
#include <chrono>

void fps_calculator(std::chrono::steady_clock::time_point& time_p1,
                      uint64_t& frame_num_init, 
                      uint64_t& frame_num_last, 
                      float& latest_fps);

