

#include <latest_frame_buffer.hpp>
#include <camera_source.hpp>
#include <stop_token>
#include <atomic>


// the idea is to use this ufnction inside a thread and try taking a frame every 1 second until the camera connects.
// If there is a frame,  publish it to the latest_frame_buffer so that processing thread takes it.
// if there is no frame, keep trying every 1 second

//  Also the function handles thread shutdown using stop_token.
//  stop token is activated if the user presses ESC on the keyboard.


void frame_aquisition (latest_frame_buffer& frame_buffer, 
                        camera_source& cam_src, 
                        std::stop_token stop_token, 
                        std::atomic<bool> & camera_connected_flag, 
                        std::string camera_path);
