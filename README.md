
# motion_track

I made this repo to build a C++20/OpenCV application for selecting, tracking an object using corner detection and sparse optical flow and a motion triggered video recorder. It displays tracked features, the object’s estimated movement direction, frame per second rate (FPS) and records video only when the object moves.

## Short demo the shows the featurs of the application
### add video link here

## Multithreading

- **Acquisition worker:** captures camera frames and handles camera disconnection and reconnection.
- **Main thread:** processes frames, tracks features, draws overlays, and displays results.
-**Video Writer worker:** records video only when the object moves.

Separate camera acquisition thread keeps camera reads and caemra reconnection attempts separate from the processing thread. This helps to have a fast and realtime processing theard and ability to manage camera aquisition without affecting processing. Also slow processing does not block frame aquisition. 
A synchronized latest-frame buffer prevents old frames from accumulating when processing falls behind.

The main thread performs all the feature selection, tracking and dispaly.

The video recorder thread records video only when the object moves. 

## Desing features:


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

## Run

Supported systems: Ubuntu 22.04 and 24.04 with a graphical desktop.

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



