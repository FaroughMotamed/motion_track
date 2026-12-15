# Require CMake 3.20 or newer.
cmake_minimum_required(VERSION 3.20)

# Define the project name, version, and programming language.
project(motion_track VERSION 0.1.0 LANGUAGES CXX)

# Locate the OpenCV modules required for image storage, display, and capture.
find_package(OpenCV 4 REQUIRED COMPONENTS core highgui videoio imgproc video)

# Build the demo executable from its source file.
add_executable(motiontrack_demo
    apps/backend_demo/main.cpp
    src/camera_source.cpp
    src/fps_counter.cpp
    src/image_overlay.cpp
    src/feature_tracker.cpp
    src/target_selection.cpp
    src/movement_estimator.cpp
    src/latest_frame_buffer.cpp
    src/frame_aquisition.cpp
    src/motion_triggered_recorder.cpp
)

# Require C++20 for this executable.
target_compile_features(motiontrack_demo PRIVATE cxx_std_20)

# Disable compiler-specific language extensions.
set_target_properties(motiontrack_demo PROPERTIES
    CXX_EXTENSIONS OFF
)

# Provide the directories containing OpenCV headers.
target_include_directories(motiontrack_demo PRIVATE
"${CMAKE_CURRENT_SOURCE_DIR}/include"
 ${OpenCV_INCLUDE_DIRS}
)

# Link the executable against the requested OpenCV libraries.
target_link_libraries(motiontrack_demo PRIVATE
    ${OpenCV_LIBS}
)

# Enable useful warnings for the selected compiler.
if(MSVC)
    target_compile_options(motiontrack_demo PRIVATE /W4 /permissive-)
else()
    target_compile_options(motiontrack_demo PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()