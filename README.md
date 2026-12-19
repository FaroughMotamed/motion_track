
# motion_track

I made this repo to build a C++20/OpenCV application for selecting, tracking an object using corner detection and sparse optical flow and a motion triggered video recorder. It displays tracked features, the object’s estimated movement direction, frame per second rate (FPS) and records video only when the object moves until the object stops.

## Demo video
Please see the video in the folder demo_video to have an understanding of how to run the app. If you are on the internet brower on github page, after clinking on the folder and then video, click VIew raw to download the video.

## Multithreading

- **Acquisition worker:** captures camera frames and handles camera disconnection and reconnection.
- **Main thread:** processes frames, tracks features, draws overlays, and displays results.
- **Video Writer worker:** records video only when the object moves and captures the object movement until stop.

Separate camera acquisition thread keeps camera reads and camera reconnection attempts separate from the processing thread. This helps to have a fast and realtime processing theard and ability to manage camera aquisition without affecting processing. Also slow processing does not block frame aquisition. 
A synchronized latest-frame buffer prevents old frames from accumulating if processing falls behind.

The main thread performs all the feature selection, tracking and dispaly.

The video recorder thread records video only when the object moves and captures the movement until stop. Since recording is slow, I moved it into a seperate thread to allow so that slow recording does not block the processing thread. 

## Desing features:
1. **Camera disconnnection/reconnection:** The frame aquisition thread can handle camera diconnection and reconnection. I moved it into a seperate thread so that frame aquituin does not slow down processing or if processing is slow, it dows not block frame aquisition.

2. **Object Tracking:** The main thread trackes the object using corner detection and sparse optical flow methods in OpenCV. It calulates the FPS, detects movement, and passes final annotated frames to the video recorder. 

3. **Motion-triggerd video recorder:** The video recorder thread runs only when the object moves and records the full motion until the object stops. In order to capture the full motion, it constantly send frames into a buffer and once motion is detected, it pre-prends pre-motion frames to another buffer, adds the current coming frames and also appends some frames after the motion is stopped (0.5 sec duration before and after motion).

4. **Proper shutdown:** If the user pressed ESC on keyboard, all the thread shutdown properly. The frame aquisition stops the camera and the recorder thread continues writing frames to disk until the video buffer is empty, and the display window closes at the end. 


## Clone on Linux

Install Git if needed:

```bash
sudo apt-get install -y git
```

Clone the repository and enter its directory:

```bash
git clone https://github.com/FaroughMotamed/motion_track.git
cd motion_track
```

## Requirments: 
A laptop or PC with Ubuntu 22.04 or Ubuntu 24.04.  
A USB camera. If there is no USB camera, the app selects 
the laptop's default camera.

## Run
From the project directory:

```bash
bash build_linux.sh
```

The script installs missing dependencies, builds, and launches the application. Internet access and sudo privileges are required when installing dependencies.

Click around the target and press **Enter** to confirm. Press **R** to select again and **Esc** to cancel selection or exit the main display. 


## TO DO

- Add a graphical user interface using Qt library.
- Separate the GUI and backend into two separate Linux processes using inter-process communication (IPC).
- For IPC, use sockets for commands, configuration, and status messages.
- FOr IPC, Use shared memory to transfer images between processes.
- Improve tracking by estimating the convex hull from the remaining points on each new frame.

### Reason to add IPC
Separate processes allow the backend to continue acquisition, tracking, and recording if the GUI closes or restarts. They also isolate GUI failures from backend operation.



