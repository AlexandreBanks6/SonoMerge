# Summary
SonoMerge is C++ software enabling a reliable, real-time (30Hz), calibrated, and easy to set up system for multi-modal ultrasound data capture. The package allows for synchronized capture of ultrasound video, 6 DOF pose  of the probe (rotation/translation), gyroscope data, accelerometer data and patient-probe interaction forces as well as a depth map, stereo infrared video, and monocular RGB stream of the scan area. This is all accomplished using equipment with a small physical footprint including the: [Intel RealSense D435](https://www.intelrealsense.com/depth-camera-d435/) camera, [Philips Lumify probe](https://www.philips.co.uk/healthcare/sites/lumify/transducers), a 6-axis force sensor developed in [1](https://ieeexplore.ieee.org/abstract/document/10542375), a router, portable tablet and laptop.

# Author & Contact Information

*Author:* Alexandre L. Banks Gadbois

*Email:* alexandre_banksgadbois@hms.harvard.edu or abanksga@unb.ca

*Affiliations:* Harvard University, University of British Columbia (Robotics and Control Laboratory; Dr. Septimiu Salcudean), University of Oxford (Noble Group Dr. Alison Noble)

# Modalities
SonoMerge leverages multi-threading to provide synchronized tracking and recording (at ~30 Hz) of the following modalities (detailed list):

- Ultrasound Video — 24-bit RGB, 1280x800 (low-latency screencast of Philips app on portable tablet)
- 6 DOF Ultrasound Probe Pose — 4x4 homogeneous transformation, translation in meters (tracked with 4 retroreflective IR markers) 
- 3-axis Gyroscope + 3-axis Accelerometer — 6x1 vector of raw IMU readings (from [ASM330LHHTR IMU](https://www.st.com/resource/en/datasheet/asm330lhh.pdf))
- 3-axis Force — 3x1 vector of force at probe tip (from sensor developed in [1](https://ieeexplore.ieee.org/abstract/document/10542375))
- Depth map — 16-bit, 848x480, use pythonscripts -> depthVideoViewer_16Bit.py to view depth (captured with Intel RealSense D435)
- Stereo Infrared — 2x8-bit grayscale, 2x848x480 (from left/right cameras of the Intel RealSense D435)
- Monocular RGB — 24-bit RGB, 848x480 (from left/right cameras of the Intel RealSense D435)

The IR and RGB cameras have been calibrated using the StereoCalibration and RGBCalibration subdirectories. All pose data is w.r.t. to the the left IR camera coordinate's system on the RealSense. Below is an image of relevant transformations in tracking the ultrasound probe pose. SonoMerge tracks the cam_T_appendage homogeneous transformation (the tracking appendage w.r.t. the left IR camera) by tracking the 4 retroreflective NDI markers making up the tracking appendage using the two IR cameras in the Intel RealSense. This is done through stereo triangulation combined with the pose estimation algorithm in [2](https://ieeexplore.ieee.org/document/10522652). The appendange_T_probe transformation is a static transformation that gives the probe tip w.r.t. the appendage and is given by appendange_T_probe=[1,0,0,0.005;0,1,0,-0.16304;0,0,1,-0.005;0,0,0,1].

![Important Transformations](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/ImportantTransformations.png)

# Installation
### Downloads
1. _Visual Studio 2019_
   - https://visualstudio.microsoft.com/vs/older-downloads/
2. _CMake_
   - https://cmake.org/
3. _OpenCV_
   - Install to preferred directory (we used root)
   - Good guide: [https://www.youtube.com/watch?v=EqoH3gspQGg](https://www.youtube.com/watch?v=EqoH3gspQGg)
   - 4.9.0
   - Should install opencv-4.9.0 and opencv_contrib-4.9.0
   - Don't need to install with GPU support
4. _Intel RealSense SDK 2.0 (librealsense)_
   - v2.52.2
   - https://github.com/IntelRealSense/librealsense/releases
   - Install using the windows Intel.RealSense.SDK-WIN10-2.54.2.5684.exe installer: [https://github.com/IntelRealSense/librealsense/releases/download/v2.54.2/Intel.RealSense.SDK-WIN10-2.54.2.5684.exe](https://github.com/IntelRealSense/librealsense/releases/download/v2.54.2/Intel.RealSense.SDK-WIN10-2.54.2.5684.exe)
5. _SCRCPY_
   - Install v3.0.2: [https://github.com/Genymobile/scrcpy/tree/v3.0.2](https://github.com/Genymobile/scrcpy/tree/v3.0.2)
6. _Visual Studio Code_
   - [https://code.visualstudio.com/download](https://code.visualstudio.com/download)
   - Install the ESP-IDF; version 1.10.0
7. _Eigen_
   - Comes with SonoMerge under "Include" directory
     
### Linking in Visual Studio

- Copy realsense2.dll (from bin\x64 of realsense install), opencv_world490.dll (from build\bin\Release folder of OpenCV install), opencv_videoio_ffmpeg490_64.dll (from build\bin\Release folder of OpenCV install), opencv_img_hash490.dll (from build\bin\Release folder of OpenCV install)
- Configure the following linking with your respective install paths:
  
  ![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/Linking_CCPP_GeneralAdditional.png)
  
  ![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/Linking_ConfigVCPP_IncludeLibrary.png)
  
  ![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/Linking_LinkerGeneralInput.png)
  
  ![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/Linking_LinkerInputAdditional.png)

# Device Specifications and Connections

Below is a diagram of the connections for the multi-modal data collection and an image of the setup in an ultrasound room. We found that for fetal ultrasound scans, the best position of the camera was: 1) When looking down from the bird's eye view, the camera is positioning about 45 degrees from the participants legs and on the opposite side of the body as the sonographer and is about 1/2 a meter awat from the scan site, 2) When looking at the side, the camera is positioned at about a 30 degree angle to the horizontal and is about 1/2 a meter above the patient.

![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/EquipmentSetup.png)

![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/ConnectionsDiagram.png)

**Tested laptop and OS:**

Runs SonoMerge software performing data collection.
- OS: Windows 11
- Laptop Make: Lenovo
- Processor: 13th Gen Intel Core i9-13900H, 2600 Mhz, 14 Cores, 20 logical processors
- RAM: 32 GB
- Required ports: 2 USB-A ports, 1 USB-C Thunderbolt port

**Router:**

Hosts a dedicated wifi connection (no internet), to stream the tablet screen with the ultrasound video to the PC for recording ultrasound frames.
- TP-Link Archer AX72 AX
- 5400Mbps
- WiFi 6 Router

**Ultrasound Probe:**

Used by sonographer and captures video streamed to portable tablet.
- Philips Lumify
- Convex Array

**Portable Tablet:**

Runs the Philips Lumify application.
- Samsung
- Galaxy Tab S7

**Depth/IR/RGB Camera:**

Captures depth map and infrared/RGB sensor streams of scan area. Tracks retroreflective markers.
- Intel RealSense
- D435i

**Retroreflective Markers:**

Passive retroreflective markers tracked by depth sensor for 6 DOF pose estimation.
- NDI
- 11mm Passive Marker Sphere

**Hard Drive:**

Can use computer's internal drive, but we use the samsung T7 connected to the computer's thunderbolt connection which has up to 1050 Mb/s which we have found enough for real-time data collection. 

# Instructions to Setup and Run

### Setup:

The system should take about 15-25 minutes to set up.

1. Setting up the dedicated network:
   - Plug in router
   - Connect PC and tablet to the same dedicated WiFi network of the router (ours is the router's IoT 5G network)
   - Connect PC to Tablet using USB A-to-USB C cable
   - Go to tablet settings -> developer options -> USB Debugging -> toggle off then on (even if it is on, toggle off then on)
   - Go to tablet settings -> developer options -> Default USB configuration -> set to Transferring files
   - Open a command prompt, cd to the scrcpy directory, and then run:
     ```
     C:\<scrcpy_directory>> adb tcpip 5555
     C:\<scrcpy_directory>> adb connect <tablet ip address>:5555      
     ```
   - Replace <tablet ip address> with the IP address of the tablet found in settings -> connections -> wifi -> gear icon beside connected network -> scroll down and select view more -> first number under 'IP Address'
   - Unplug usb connection from tablet to laptop
   - To start mirroring the tablet screen run:
     ```
     C:\<scrcpy_directory>> ./scrcpy --max-size 1920 --video-bit-rate 6M --max-fps 30 --video-codec=h265 --video-encoder=OMX.qcom.video.encoder.hevc.cq
     ```
   - Make sure not to minimize scrcpy window and ensure all of it is on the screen. You can pull other windows in front of it though.
   - If setting up the dedicated network doesn't work, run the following commands and try the above steps again:
     ```
     C:\<scrcpy_directory>> adb kill-server
     C:\<scrcpy_directory>> adb start-server     
     ```
     
2. Force sensor
   - Connect ultrasound probe's force sensor to laptop via USB-A. Use USB-A female-to-male extender if you need extra cable
   - Press and hold the button on force sensor for 5 seconds to start streaming force readings
4. RealSense
   - Ensure the IR emitter holder is mounted to the RealSense if it is not already (see image below)
   - Mount RealSense on tripod
   - Plug Intel RealSense into Laptop via USB-C to USB-A cable
   - Plug two IR emitters into a power source via USB-C to USB-A (power source can either be laptop or standard phone charger)
   ![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/IRMount.png)

### Running Code:

The code is development code and does not have a comprehensive UI. 
1. Navigate to main.cpp
2. Change "data_root_path" the data root where you want data to be stored
3. Change "data_participant_directory" to the name of the directory for this scan
4. Build and Run in Visual Studio (ctrl+F5) with Release and x64 modes set
5. Zeroing and getting registration sweeps:
   - UI will prompt to ask sonographer to hold probe vertically and zero. Press enter to zero.
   - Then sonographer sweeps from pelvis -> fundus landmark. Press Enter at start (pelvis) and end (fundus) landmarks.
   - Finally, sonographer sweeps from right lateral -> left lateral. Press Enter at start (right lateral) and end (left lateral) landmarks.
6. Leave code running until end of data collection and then quit window.

# Data Captured Directory
The multi-modal data captured with SonoMerge is saved to a directory as shown in the following image. The 16-bit depth, 8-bit left/right IR, 24-bit RGB, and 24-bit RGB ultrasound videos are all saved as separate .avi files. The pose, force, gyroscope, accelerometer, calibration and time stamps/frame numbers (for syncrhonizing with the stored videos) are all in the "scandata_<datetime>.csv".

![](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/DirectoryOrganization.png)

The .csv file that SonoMerge stored is organized as follows:

### Calibration Data Rows:

- Row 1: Column labels
- Row 3: The 'force zeroing', which are the readings from the force sensor taken at the start of the scan when the sonographer is asked to hold the probe vertically (like zeroing a scale).
- Row 5-7: The force calibration matrix (3x13) converts the raw force readings (1x12 vector) to x,y,z forces. The final column of the force calibration matrix is the contstant offset. These values are taken from calibrating the force sensor with the ATI sensor at the UBC robotics lab.
- Row 9-11: A calibration matrix to compensate for errors in the original force calibration matrix (rows 5-7 above). Not currently implemented, therfore set to identity.
- Row 13 & 15: Left and right IR camera intrinsics (calibration matrix and distortion coefficients)
- Row 17,19,21,23: The stereo camera (left/right IR) calibration params.
- Row 25: The depth scale (bits to meters) of the depth map.

### Columns:

- Col 1: System Time (unix time with seconds.miliseconds)
- Col 2: Run Time (seconds.miliseconds)
- Col 3 & 4: Frame numbers of Intel RealSense (Depth Frame #) and ultrasound (US Frame #) corresponding to each row in the .csv
- Col 7-18: Homogeneous transformation cam_T_appendage. Translation in meters
- Col 20-31: Raw force sensor readings from 12 hall effect sensors
- Col 33-35: Converted x,y,z force sensor readings
- Col 37: Temperature (always zero, ignore)
- Col 38-40: Gyroscope readings. Use following equation to convert to rad/sec: g=((g*35)/1000)*(pi/180) where g is the per-axis gyroscope reading
- Col 41-43: Accelerometer readings. Use following equation to convert to m/(s^2): a=((a*0.122)/1000)*(9.80665) where a is the per-axis accelerometer reading

# Pose and Force Estimation Accuracy
The pose estmiation accuracy of SonoMerge is (NDI Polaris tracker is used as gold standard): 

- Position RMSE (mm):
  - x: 3.48
  - y: 1.92
  - z: 2.94
  - Total: 4.95
- Rotation RMSE (degrees):
  - x: 1.23
  - y: 1.53
  - z: 1.17
  - Total: 2.30
Force estimation accuracy depends on calibration of the force sensor and should be evaluated per force sensor.


# Detailed Code Descriptions

### ObstetricUS_Project.sln
- Main Visual Studio project file

### main.cpp
- Initializes the different devices
- Coordinates the different threads (realsense camera, pose tracker, force sensor thread, ultrasound frame streamer)
- Displays video streams in real-time if desired
- Allows adjusting the real-time display and data capture parameters

### RealSense Class (RealSense.h & RealSense.cpp)
- Runs on separate thread
- The software interface with the Intel RealSense camera
- The main public functions are:
  - RealSenseInit() -> Initializes the width/height, frames per second, if the laser is enabled, the laser power, the gain of the IR cameras, if we are filtering, and the autoexposure
  - start() -> Begins the RealSense thread (receiving frames)
  - stop() -> Ends the RealSense thread (stops receiving frames)
 For pose tracking using the retroreflective NDI markers, it was found that enabling the laser with a power of 50, setting the gain to 16, disabling the autoexposure and setting the manual exposure to 1000 worked best.

### ShellSensorReader Class (ShellSensorReader.h & ShellSensorReader.cpp)
- Runs on separate thread
- Reads the force sensor and IMU, runs on separate thread
- Reads the force sensor and IMU as lines from the serial buffer sent over USB from the force sensor
- The force serial lines start with the "FSN:" tag, and the IMU line starts with the "TGA:" tag

### USVideoStreaming class (ShellSensorReader.h & ShellSensorReader.cpp)
- Runs on separate thread
- Captures the ultrasound video from the scrcpy window using getFrame() function
- Ensure WINDOWDISPLAYNAME is set to the name of the scrcpy window

### IRSementation Class (IRSementation.h & IRSementation.cpp)
- Called by pose tracker class to segment the markers in the IR frames and triangulate them in 3D space
- Pass camera calibration params to this to do segmentation & triangulation correctly
- We found 'blob' detection worked best in setDetectionMode()

### PoseTracker Class (PoseTracker.h & PoseTracker.cpp)
- Runs on separate thread
- Used to compute cam_T_appendage homogeneous transformation
- Pass the rigid geometry of the four markers as a vector of Eigen 3 vectors
- We found setting the pose_filterJumps to true worked best
- Call the update() method to pass the two infrared frames to the pose tracker
- The pose is returne using getPose() after waiting for a new pose to be available in a thread-safe way (see main.cpp)

### FTFirmware Directory
- Contains the code that must be flashed to the force sensor via the USB interface
- Must use Visual Studio Code and the ESP-IDF Extension
- This directory contains a README for mor information on the force sensor firmware

### pythonscripts->depthVideoViewer_16Bit.py
- Enables us to view the depth video using OpenCV

### StereoCalibration Directory
- Run this and capture a series of checkerboard images to calibrate the two IR cameras
- Make sure to set the correct checkerboard dimensions using the class constructor
- Saves camera calibration to a .yaml file

### RGBCalibration Directory
- Run this and capture a series of checkerboard images to calibrate the RGB Camera
- Make sure to set the correct checkerboard dimensions using the class constructor
- Saves camera calibration to a .yaml file
  
# Changing Settings
A number of display and data capture settings can be changed directly in the main.cpp function:
- show_us_stream -> Shows the us stream
- show_pose -> Shows the pose on entire image
- show_clip_area_andkeypoints -> Show the clipped area around the marker, also show keypoints
- show_ir -> Shows the left ir frame
- show_depth -> shows the depth map
- realsense_timeout -> Thread timeout for the Realsense. Frame Grabber Returns False if waiting more than 35 ms (not a polling approach, but safeguard)
- pose_markerDiameter -> IR Marker diameter in meters
- pose_filterJumps -> Filter jumps in pose tracking
- float pose_jumpThresholdMetres -> Threshold of jump to start filtering
- pose_smoothing -> If we are smoothing pose
- posetracker_timeout -> We wait give pose tracker thread this amount of time to update pose (not a polling approach)
- forcesensor_timeout -> force grabber returns NaN's if waiting more than this
- us_timeout = 2 -> We wait for 2 ms for us frames, else return NaN's (this is not a polling approach)'

The RealSense.h class has a number of constants that can be changed. We found the ones currently set worked best for pose estimation.
USVideoStreaming.h has a variable that you must change depending on the name of the scrcpy window we are capturing frames from.
IRSegmentation.h has constants that can be changed for the blob detection. We found the current parameter values worked best.

# License
This work is protected under the [Apache-2.0](https://www.apache.org/licenses/LICENSE-2.0) license.
